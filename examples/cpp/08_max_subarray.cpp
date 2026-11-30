// 08_max_subarray.cpp: the largest sum of consecutive numbers (Kadane's algorithm),
// written the way a contest solution is. Tests the "Test all samples" run mode.
// Its samples sit next to it: 08_max_subarray.in / .out, then .2.in / .2.out and .3.in / .3.out.
// Choose "Test all samples" in What F5 does and press F5: three tests, three verdicts.
// Sample 2 has only negative numbers and sample 3 does not fit in an int: change the two
// "long long" below to "int" and watch sample 3 fail.
// Standard: C++11 or newer.
#include <algorithm>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    long long best = 0, current = 0;
    for (int i = 0; i < n; ++i) {
        long long x;
        std::cin >> x;
        current = (i == 0) ? x : std::max(x, current + x);   // extend the run, or start again at x
        best = (i == 0) ? current : std::max(best, current);
    }
    std::cout << best << '\n';
    return 0;
}
