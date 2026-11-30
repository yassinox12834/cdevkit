/* C/C++ DevKit run helper (Linux and macOS).
 *
 * Usage: devkit-run <stats file> <program> [arguments...]
 *
 * Starts the program, waits for it and writes its peak memory (ru_maxrss: kilobytes on
 * Linux, bytes on macOS) to <stats file>. Why a helper: a process forked from the
 * launcher inherits the launcher's memory until exec, and Linux counts that in the child's
 * ru_maxrss, so measuring from Python reported the size of Python and Qt instead of the
 * program's. This helper is tiny, so what it adds is negligible.
 *
 * The exit status is passed through: a normal exit returns the same code, a crash
 * re-raises the same signal, so the launcher still reads "killed by SIGSEGV".
 * Built once with the user's GCC into ~/.cdevkit/bin (devkit/toolchain.py).
 */
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc < 3) {
        fputs("usage: devkit-run <stats file> <program> [arguments...]\n", stderr);
        return 125;
    }
    pid_t pid = fork();
    if (pid < 0) {
        perror("devkit-run: fork");
        return 126;
    }
    if (pid == 0) {
        execv(argv[2], argv + 2);
        perror("devkit-run: cannot start the program");
        _exit(127);
    }
    int status = 0;
    struct rusage usage;
    while (wait4(pid, &status, 0, &usage) < 0) {
        if (errno != EINTR) {
            return 126;
        }
    }
    FILE *f = fopen(argv[1], "w");
    if (f) {
        fprintf(f, "%ld\n", (long)usage.ru_maxrss);
        fclose(f);
    }
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    if (WIFSIGNALED(status)) {
        int sig = WTERMSIG(status);
        struct rlimit none = {0, 0};
        setrlimit(RLIMIT_CORE, &none);      /* the program already wrote its core file, if any */
        signal(sig, SIG_DFL);
        kill(getpid(), sig);
    }
    return 128;
}
