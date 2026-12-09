/*
 * AnyPush — AI explanation
 * Problem: LeetCode - Match Substring After Replacement (Hard)
 * Language: C
 *
 * Approach:
 * This solution uses a 128x128 boolean lookup table to precompute all valid character
 * transformations, including self-mappings. It then slides the pattern `sub` across
 * string `s`, verifying character matches in constant time per position via the table.
 *
 * Complexity:
 * - Time: O(N * M + K), where N and M are lengths of s and sub, and K is mappings size.
 *   Checking each substring window takes at most M steps using the O(1) transition table.
 * - Space: O(1) auxiliary space, since the 128x128 table has a fixed, constant footprint.
 *
 * Trade-off & Design Choice:
 * Precomputing allowed replacements into an adjacency matrix trades a tiny setup overhead
 * for fast O(1) validation during the sliding window phase, avoiding repeated searches
 * through the mapping array.
 *
 * Learning Note:
 * A naive approach would repeatedly scan the mappings list for every character comparison
 * inside the window, blowing up the time complexity significantly. Precomputing bypasses
 * that redundant work entirely, though memory could be optimized further into a bitset
 * if ASCII range constraints were tighter.
 */

bool matchReplacement(char* s, char* sub, char** mappings, int mappingsSize, int* mappingsColSize) {
    bool can[128][128] = {false};

    for (int c = 0; c < 128; can[c][c] = true,c++);
    for (int i = 0; i < mappingsSize; can[(unsigned char)mappings[i][0]][(unsigned char)mappings[i][1]] = true,i++);

    int n = strlen(s);
    int m = strlen(sub);

    for (int i = 0,j=0; i <= n - m; j=0,i++) {
        while (j < m && can[(unsigned char)sub[j]][(unsigned char)s[i + j]])
            j++;
        if (j == m)
            return true;
    }

    return false;
}
