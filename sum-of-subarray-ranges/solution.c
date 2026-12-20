/*
 * AnyPush — AI explanation
 * Problem: Sum of Subarray Ranges (LeetCode Medium)
 * Language: C
 *
 * Core Idea:
 * Instead of evaluating every subarray, we find the contribution of each
 * element as the minimum and maximum across all subarrays it spans.
 * Monotonic stacks efficiently determine how far each element can extend
 * to the left and right before hitting a smaller or larger value.
 *
 * Complexity:
 * - Time:  O(N) because each element is pushed and popped from the stack at most once.
 * - Space: O(N) to store the monotonic stack indices up to the array size.
 *
 * Why this approach:
 * A naive nested-loop solution checks all O(N^2) subarrays, which TLEs for
 * large inputs. Transforming the problem into bounded-range contributions
 * trades extra stack logic for a massive speedup, dropping the time to linear.
 *
 * Improvement note:
 * While optimal, running two separate passes (one for mins, one for maxes)
 * duplicates the stack boilerplate. A more unified approach could compute
 * both contributions in a single pass, though at the cost of slightly
 * higher cognitive overhead.
 */

long long subArrayRanges(int* nums, int numsSize) {
    int stack[numsSize];
    int top = 0;
    long long res = 0;

    for (int i = 0; i <= numsSize; i++) {
        while (top > 0 && (i == numsSize || nums[stack[top - 1]] >= nums[i])) {
            int mid = stack[--top];
            int left = top > 0 ? stack[top - 1] : -1;
            res -= (long long)nums[mid] * (mid - left) * (i - mid);
        }
        if (i < numsSize) 
            stack[top++] = i;
    }

    top = 0;
    for (int i = 0; i <= numsSize; i++) {
        while (top > 0 && (i == numsSize || nums[stack[top - 1]] <= nums[i])) {
            int mid = stack[--top];
            int left = top > 0 ? stack[top - 1] : -1;
            res += (long long)nums[mid] * (mid - left) * (i - mid);
        }
        if (i < numsSize) 
            stack[top++] = i;
    }

    return res;
}
