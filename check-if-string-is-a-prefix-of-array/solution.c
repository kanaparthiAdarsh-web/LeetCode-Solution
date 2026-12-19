/*
 * AnyPush — AI explanation
 * Problem: Check If String Is a Prefix of Array (LeetCode)
 * Language: C
 *
 * Core idea: Iterate through the array of words while simultaneously matching characters against the target string s. We advance pointers on both the current word and s in lockstep, immediately failing on any mismatch. If we successfully reach the null terminator of s right after completing a word, we return true; if s runs out mid-word or words run out before s, we reject it.
 *
 * Time Complexity: O(N) where N is the total length of the characters processed, since each character in s and the words is visited at most once.
 * Space Complexity: O(1) auxiliary space, as no extra memory or dynamic allocation is used beyond existing pointers.
 *
 * Why this approach: It completely avoids the trap of a naive concatenation strategy, which would require allocating a new string buffer, copying every word into it, and then performing a full string comparison. By avoiding heap allocations and string concatenation, this in-place pointer traversal eliminates unnecessary memory overhead and reduces constant-factor CPU time to the absolute minimum.
 *
 * Room for improvement: While optimal in practice, a more naive attempt would have built the prefix string via strcat or manual loops first, costing O(N) extra space and redundant full-string scans. A minor edge-case cleanup could be adding an early length check (comparing strlen(s) to the total character count of words) to reject mismatched sizes upfront, though our current single-pass logic is already efficient enough for standard constraints.
 */

bool isPrefixString(char* s, char** words, int wordsSize) {
    for (int i = 0; i < wordsSize; i++) {
        for (char* w = words[i]; *w ; w++, s++)
            if (*s != *w) 
                return false;
        if (*s == '\0') 
            return true;
    }
    return false;
}
