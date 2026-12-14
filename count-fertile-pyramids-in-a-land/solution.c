/*
 * AnyPush — AI explanation
 * Problem: Count Fertile Pyramids in a Land (LeetCode Hard)
 * Approach: Dynamic programming applied bottom-up (and then top-down) directly on the grid.
 * Each cell stores the maximum height of a pyramid rooted there by looking at its three neighbors below (or above).
 * Time Complexity: O(M * N) because we traverse the grid a constant number of times.
 * Space Complexity: O(1) auxiliary space by mutating the input grid in-place to store DP states.
 * Why this approach: A naive check of all possible pyramids at every cell would cost O(M^2 * N^2) or worse,
 * recalculating overlapping subpaths repeatedly; in-place DP avoids this by reusing previous results.
 * Improvement/Trade-off: Mutating the input grid is space-optimal and fast, but destroys the original data.
 * Allocating external O(M * N) memory would preserve the input at the cost of cache misses and heap overhead.
 */

int countPyramids(int** grid, int gridSize, int* gridColSize) {
    int m = gridSize, n = gridColSize[0];
    if (m < 2 || n < 3) return 0;

    int ans = 0;

    for (int r = m - 2; r >= 0; r--) {
        for (int c = 1; c < n - 1; c++)
            if (grid[r][c]) {
                int h = grid[r + 1][c - 1];
                if (grid[r + 1][c] < h) 
                    h = grid[r + 1][c];
                if (grid[r + 1][c + 1] < h) 
                    h = grid[r + 1][c + 1];
                grid[r][c] = h + 1;
                ans += h;
            }
        for (int c = 1; c < n - 1; c++)
            if (grid[r + 1][c] > 1) 
                grid[r + 1][c] = 1;
    }
    for (int c = 1; c < n - 1; c++)
        if (grid[0][c] > 1) 
            grid[0][c] = 1;

    for (int r = 1; r < m; r++)
        for (int c = 1; c < n - 1; c++)
            if (grid[r][c]) {
                int h = grid[r - 1][c - 1];
                if (grid[r - 1][c] < h) 
                    h = grid[r - 1][c];
                if (grid[r - 1][c + 1] < h) 
                    h = grid[r - 1][c + 1];
                grid[r][c] = h + 1;
                ans += h;
            }

    return ans;
}
