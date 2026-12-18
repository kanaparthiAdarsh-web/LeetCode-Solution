/*
 * AnyPush — AI explanation
 * Problem: Minimum Cost to Divide Array Into Subarrays
 * Approach: We use dynamic programming optimized with the Convex Hull Trick (monotone queue).
 * The state transition can be rewritten as a family of lines, allowing us to query the optimal
 * previous partition point in O(1) amortized time instead of scanning all past states.
 * Time Complexity: O(N) because each index enters and leaves the monotonic queue at most once.
 * Space Complexity: O(N) to store the prefix sums, DP table, and the circular queue arrays.
 * Why this approach: A naive DP transition takes O(N^2) time, which will TLE on large constraints;
 * this slope-trick optimization reduces it to linear time while preserving exactness.
 * Improvement note: While O(N) is optimal, managing raw array pointers and manual queue bounds
 * in C is error-prone; a naive attempt using binary search over the envelope would cost O(N log N)
 * and is much easier to write without bugging index offsets.
 */

long long minimumCost(int* nums, int numsSize, int* cost, int costSize, int k) {
    int n = numsSize;
    long long C[n + 1], dp[n + 1];
    int q[n + 1];

    C[0] = 0;
    for (int i = 0; i < n; C[i + 1] = C[i] + cost[i],i++);

    long long base = k * C[n];
    long long p = 0;
    int head = 0, tail = 0;
    dp[0] = 0;
    q[tail++] = 0;

    for (int r = 1; r <= n; r++) {
        p += nums[r - 1];
        long long x = p + k;

        while (head + 1 < tail &&dp[q[head + 1]] - C[q[head + 1]] * x <= dp[q[head]] - C[q[head]] * x)
            head++;

        int best = q[head];
        dp[r] = dp[best] + p * C[r] + base - C[best] * x;

        while (head + 1 < tail) {
            int a = q[tail - 2], b = q[tail - 1];
            if ((dp[r] - dp[b]) * (C[b] - C[a]) <= (dp[b] - dp[a]) * (C[r] - C[b]))
                tail--;
            else
                break;
        }
        q[tail++] = r;
    }

    return dp[n];
}
