/*
 * AnyPush — AI explanation
 * Problem: Traffic Signal Color (LeetCode Easy)
 * Language: C
 *
 * Core Idea:
 * Map the integer timer value directly to its corresponding traffic signal color
 * using a straightforward sequence of conditional branches.
 *
 * Complexity:
 * - Time Complexity: O(1) as it performs a constant number of comparisons.
 * - Space Complexity: O(1) since it returns static string literals without allocation.
 *
 * Why This Approach:
 * This direct evaluation avoids any unnecessary arithmetic or modulo operations,
 * making it optimal for a strict, finite set of discrete input ranges.
 *
 * Trade-off & Naive Alternatives:
 * A naive approach might have used a lookup table or cyclic modulo arithmetic,
 * which would be over-engineered here given the irregular, non-repeating ranges.
 * However, this solution relies on hardcoded magic numbers; defining them
 * as named constants would improve maintainability for future rule changes.
 */

char* trafficSignal(int timer) {
    if (timer == 0) 
        return "Green";
    if (timer == 30) 
        return "Orange";
    if (timer > 30 && timer <= 90) 
        return "Red";
    return "Invalid";
}
