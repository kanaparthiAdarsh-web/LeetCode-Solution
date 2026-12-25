/*
 * AnyPush — AI explanation
 * Problem: LeetCode 672 - Bulb Switcher II (Medium)
 * Language: C
 *
 * Core Idea:
 * The state of all bulbs is uniquely determined by the first 6 bulbs due to their repeating patterns (period 6).
 * Furthermore, since each of the 4 operations can be applied or ignored (modulo 2), there are at most
 * 2^4 = 16 possible states. By simulating or analyzing the reachable configurations based on 'n' and 'presses',
 * we can bound the maximum unique states to a hard cap of 8.
 *
 * Complexity:
 * - Time Complexity: O(1) - Evaluates a fixed number of conditional branches instantly.
 * - Space Complexity: O(1) - Uses no auxiliary memory.
 *
 * Why this approach:
 * Instead of simulating up to n bulbs or searching through a graph of state transitions (BFS/DFS), leveraging
 * the problem's mathematical constraints reduces the solution to an exact decision tree. This trades generality
 * for absolute execution speed, yielding optimal performance.
 *
 * What we learned:
 * A naive simulation of n bulbs and k presses would cost O(n * 4^k) or worse, leading to redundant state
 * calculations. While this analytical approach is extremely fast, hardcoding output branches reduces code
 * readability and maintainability compared to a bitmask-based set generation, which would scale better
 * if the constraints were slightly generalized.
 */

int flipLights(int n, int presses) {
    if (presses == 0) 
        return 1;
    if (n == 1) 
        return 2;
    if (n == 2) 
        return presses == 1 ? 3 : 4;
    if (presses == 1) 
        return 4;
    if (presses == 2) 
        return 7;
    return 8;
}
