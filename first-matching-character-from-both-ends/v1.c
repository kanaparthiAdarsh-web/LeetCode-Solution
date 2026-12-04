/*
 * AnyPush — AI explanation
 * Problem: First Matching Character From Both Ends (LeetCode Easy)
 * Language: C
 *
 * Core Idea:
 * We use a two-pointer approach starting from both ends of the string and
 * moving inward simultaneously. By checking corresponding pairs (s[i] and s[n-1-i])
 * at each step and returning the first index where they match, we naturally find
 * the outermost matching
 */

int firstMatchingIndex(char* s) {
    int n = strlen(s);
    for (int i = 0; i <= n - 1 - i; i++)
        if (s[i] == s[n - 1 - i])
            return i;
    return -1;
}
