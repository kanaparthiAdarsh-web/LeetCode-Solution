/*
 * AnyPush — AI explanation
 * This solution employs binary search on the potential answer range. For any given number `X`, we efficiently calculate how many ugly numbers are less than or equal to `X` using the Principle of Inclusion-Exclusion, involving `a`, `b`, `c`, and their LCMs. The binary search then finds the smallest `X` for which this count is at least `n`.
 *
 * Time complexity is `O(log(MAX_VAL))` where `MAX_VAL` is the maximum possible result (approx 2e9), as binary search performs constant work per iteration. Space complexity is `O(1)`.
 *
 * This approach is highly efficient for large `n` because it works on the magnitude of the answer directly. A naive iterative generation (e.g., using a min-heap) would be `O(n log n)` or `O(n)`, prohibitively slow for `n` up to 10^9.
 *
 * A minor improvement could involve using `__int128` for LCM calculations if `a, b, c` were significantly larger, to guarantee no intermediate overflows, though `long long` suffices here.
 */

static long long gcd(long long x, long long y) {
    while (y != 0) {
        long long t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static long long lcm(long long x, long long y) {
    return (x / gcd(x, y)) * y;
}

int nthUglyNumber(int n, int a, int b, int c) {
    long long A = a, B = b, C = c;
    long long ab = lcm(A, B);
    long long ac = lcm(A, C);
    long long bc = lcm(B, C);
    long long abc = lcm(ab, C);

    long long low = 1, high = 2000000000LL;
    while (low < high) {
        long long mid = low + (high - low) / 2;
        long long cnt = mid / A + mid / B + mid / C
                      - mid / ab - mid / ac - mid / bc
                      + mid / abc;
        if (cnt < n)
            low = mid + 1;
        else
            high = mid;
    }

    return (int)low;
}
