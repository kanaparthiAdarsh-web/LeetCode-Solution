/*
 * AnyPush — AI explanation
 * Approach:
 * The solution segments the array into maximal non-decreasing contiguous blocks.
 * It then evaluates each single block (with the allowance of fixing one element to
 * extend it to the array's limits) and checks adjacent blocks to see if they can
 * be merged by modifying at most one boundary element.
 *
 * Complexity:
 * Time Complexity: O(N) because the linear scan visits each element a constant number of times.
 * Space Complexity: O(1) as only a few pointer and boundary variables are maintained.
 *
 * Trade-offs & Rationale:
 * This interval-merging approach avoids the heavy machinery of segment trees or
 * dynamic programming state-tracking tables, keeping code overhead minimal in C.
 * A more naive O(N^2) brute-force attempt would test every possible single-element
 * replacement individually, which is wasteful and prone to Time Limit Exceeded
 * verdicts on large datasets.
 *
 * Room for Improvement:
 * While optimal in complexity, the index-tracking logic requires careful handling
 * of edge cases for adjacent block merges; a cleaner stream-based state machine
 * could potentially reduce the branching complexity.
 */

int longestSubarray(int* nums, int numsSize) {
    if (numsSize <= 2) 
        return numsSize;

    int ans = 1;
    int prevStart = -1, prevEnd = -1;
    int i = 0;

    while (i < numsSize) {
        int start = i;
        while (i + 1 < numsSize && nums[i] <= nums[i + 1])
            i++;
        int end = i;
        int len = end - start + 1;

        int ext = len + 1 < numsSize ? len + 1 : numsSize;
        if (ext > ans) 
            ans = ext;

        if (prevStart != -1) {
            int prevLen = prevEnd - prevStart + 1;
            if ((prevLen >= 2 && nums[prevEnd - 1] <= nums[start]) ||
                (len >= 2 && nums[prevEnd] <= nums[start + 1])) {
                if (prevLen + len > ans) 
                    ans = prevLen + len;
            }
        }

        prevStart = start;
        prevEnd = end;
        i++;
    }

    return ans;
}
