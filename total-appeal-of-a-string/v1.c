/*
 * AnyPush — AI explanation
 * Problem: Total Appeal of A String (LeetCode Hard)
 * Language: C
 *
 * Core Idea:
 * Compute the total appeal by iterating through the string and maintaining the cumulative appeal sum ending at the current character. When considering character s[i], all previous substrings ending at i gain an extra distinct character if s[i] has not appeared recently. By tracking the last seen position of each of the 26 lowercase letters, we instantly add the number of new substrings where s[i] contributes its appeal.
 *
 * Complexity:
 * Time: O(N) where N is the length of the string, since we make a single pass with O(1) character updates.
 * Space: O(1) auxiliary space, because the tracking array is fixed at a size of 26 regardless of input length.
 *
 * Why This Approach:
 * Brute force generates all possible substrings in O(N^3) or optimized O(N^2) time, which easily TLEs for large inputs. This dynamic programming-like contribution technique reduces the problem to linear time by analyzing how each character expands the appeal of existing substrings on the fly.
 *
 * Trade-off & What We Learned:
 * A naive attempt often tries to store substring states or use sets, leading to massive memory overhead. While our O(1) space tracking is optimal, hardcoding the alphabet size to 26 restricts this solution strictly to lowercase English letters; generalizing to Unicode or arbitrary alphabets would require a hash map instead of a static array.
 */

long long appealSum(char* s) {
    int last[26] = {0};
    long long cur = 0;
    long long total = 0;

    for (int i = 0,c,pos; s[i] ; c = s[i] - 'a',pos = i + 1,cur += pos - last[c],last[c] = pos,total += cur,i++);

    return total;
}
