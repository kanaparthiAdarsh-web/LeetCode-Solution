/*
 * AnyPush — AI explanation
 * Approach: We find the longest valid arithmetic sequences by anchoring on base differences and greedily extending them. When a mismatch is encountered, we check if modifying at most one element (either bridging a gap ahead or absorbing a trailing element) can merge two adjacent segments into a single valid progression.
 * Time Complexity: O(N) because the pointer i jumps forward across elements without redundant backtracking.
 * Space Complexity: O(1) as it operates entirely in place using a few scalar variables.
 * Why this approach: A naive O(N^3) brute-force check of every possible element modification is far too slow for large inputs, while O(N^2) dynamic programming tables risk unnecessary memory overhead. This linear greedy scan balances optimal runtime with minimal state tracking.
 * Room for improvement: While fast, the logic is branch-heavy and tightly coupled to specific gap offsets; a cleaner state-machine or interval-merging abstraction could reduce off-by-one edge cases while maintaining the same linear bound.
 */

int longestArithmetic(int* nums, int numsSize) {
    int ans = 3;
    int i = 0;

    while (i < numsSize - 1) {
        int d = nums[i + 1] - nums[i];
        int j = i + 1;
        while (j + 1 < numsSize && nums[j + 1] - nums[j] == d)
            j++;

        int len = j - i + 1;
        if (len + 1 > ans) 
            ans = len + 1;

        if (j + 2 < numsSize && nums[j + 2] - nums[j] == 2 * d) {
            int k = j + 2;
            while (k + 1 < numsSize && nums[k + 1] - nums[k] == d)
                k++;
            if (k - i + 1 > ans) 
                ans = k - i + 1;
        }

        if (i >= 2 && nums[i] - nums[i - 2] == 2 * d)
            if (j - i + 3 > ans) 
                ans = j - i + 3;

        i = j;
    }

    return ans > numsSize ? numsSize : ans;
}
