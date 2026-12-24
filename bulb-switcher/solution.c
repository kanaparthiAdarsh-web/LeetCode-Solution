/*
 * AnyPush — AI explanation
 * Problem: LeetCode 319 - Bulb Switcher (Medium)
 * Language: C
 *
 * Core Idea:
 * A bulb ends up on if and only if it is toggled an odd number of times.
 * Each bulb i is toggled on round j if j divides i. Thus, bulb i has an
 * odd number of divisors if and only if i is a perfect square. The problem
 * therefore reduces to counting how many integers between 1 and n are perfect
 * squares, which is simply the integer square root of n.
 *
 * Complexity:
 * - Time Complexity: O(1) as it requires a single constant-time math operation.
 * - Space Complexity: O(1) with no extra memory allocated.
 *
 * Why this approach:
 * Skipping simulation entirely trades an O(n) loop or O(n log n) sieve for
 * pure O(1) mathematical reduction. For constraints up to 10^9, simulation
 * would TLE, whereas this closed-form solution executes instantly.
 *
 * Trade-off & Naive Approach:
 * A naive simulation toggling arrays up to n would cost O(n) time and space,
 * failing on large inputs. While that iterative approach helps build intuition
 * for divisor patterns, this algebraic shortcut is the only way to scale.
 */

int bulbSwitch(int n) {
    return (int)sqrt(n);
}
