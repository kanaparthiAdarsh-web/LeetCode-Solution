/*
 * AnyPush — AI explanation
 * Problem: Replace All Digits with Characters (LeetCode Easy)
 * Language: C
 *
 * Core Idea:
 * Iterates through the string by jumps of two, using each even-indexed
 * character as a base value and directly mutating the subsequent odd-indexed
 * digit character by adding the numeric offset of its predecessor.
 *
 * Complexity:
 * Time: O(n) because we traverse the string once with a constant-time step.
 * Space: O(1) as mutations are applied in-place without allocating extra memory.
 *
 * Why this approach:
 * In-place mutation avoids dynamic memory allocation overhead and pointer
 * management, making this solution extremely lightweight and cache-friendly.
 *
 * What a naive attempt would cost:
 * A less optimal approach might allocate a new string buffer or use library
 * functions like sprintf, costing O(n) auxiliary space and unnecessary function
 * call overhead for a trivial arithmetic transformation.
 */

char* replaceDigits(char* s) {
    for (int i = 0; s[i] && s[i + 1] ;  s[i + 1] += s[i] - '0',i += 2);
    return s;
}
