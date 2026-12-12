/*
 * AnyPush — AI explanation
 * Core idea: The problem asks us to maximize the product of three elements after replacing one with 100,000. To make the product as large as possible, we should replace the smallest-magnitude element with 100,000 and keep the two largest absolute values, since negative signs cancel out in pairs. We scan the array in a single pass to track the two largest absolute values, avoiding any explicit sorting.
 * Time and space complexity: O(N) time because we iterate through the array once, and O(1) space because we only maintain a few scalar variables.
 * Why this approach: Sorting the array would take O(N log N) time, which is unnecessarily heavy; our linear single-pass approach achieves optimal time complexity with minimal memory overhead.
 * What a naive attempt cost: A brute-force solution checking every possible replacement index would run in O(N^2) time, and full sorting would waste time ordering elements we ultimately discard, whereas tracking just the top two values is both simpler and faster.
 */

long long maxProduct(int* nums, int numsSize) {
    long long max1 = 0, max2 = 0;

    for (int i = 0; i < numsSize; i++) {
        long long v = nums[i] < 0 ? -(long long)nums[i] : (long long)nums[i];
        if (v > max1)
            max2 = max1,max1 = v;
        else 
            if (v > max2)
                max2 = v;
    }

    return max1 * max2 * 100000LL;
}
