/*
 * AnyPush — AI explanation
 * Problem: Subsequence After One Replacement (LeetCode Medium)
 * Language: C
 *
 * Approach: We determine if string t can be formed from s by allowing at
 * least one character match to be satisfied via cyclic replacement (e.g., 'a'->'b').
 * We precompute a suffix match array (suff) to know how far the remaining tail
 * of s can match the tail of t, then greedily match prefixes of s and t.
 *
 * Time Complexity: O(n + m), because both the backward suffix scan and the
 * forward greedy pass traverse s and t at most once.
 * Space Complexity: O(n) auxiliary memory, used to store the right-to-left
 * suffix match boundaries.
 *
 * Why this approach: A naive brute-force check of every possible replacement
 * location would lead to O(n * m) time, which fails on larger constraints.
 * Precomputing suffix boundaries allows us to split the matching decision into
 * independent prefix and suffix components, dropping the complexity to linear time.
 *
 * Room for improvement: The suffix array allocation could be avoided entirely
 * by keeping track of just the minimum required remaining index during a single
 * forward pass, eliminating the O(n) heap allocation overhead.
 */

bool canMakeSubsequence(char* s, char* t) {
    int n = strlen(s), m = strlen(t);
    if (n > m) 
        return false;

    int* suff = (int*)malloc((n + 1) * sizeof(int));
    suff[n] = m;
    for (int i = n - 1, j = m - 1; i >= 0; suff[i] = j--,i--)
        while (j >= 0 && t[j] != s[i]) 
            j--;

    for (int k = 0, j = 0; k < n; k++) {
        if (j < suff[k + 1]) {
            free(suff);
            return true;
        }
        while (j < m && t[j] != s[k]) 
            j++;
        if (j++ == m) 
            break;
    }

    free(suff);
    return false;
}
