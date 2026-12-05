/*
 * AnyPush — AI explanation
 * Approach: We simulate the adjacent removal process in a single pass using the input string itself as a stack via an in-place write pointer. When the current character forms a valid adjacent pair with the top of our stack, we pop it by decrementing the pointer; otherwise, we push the character.
 * Time Complexity: O(n) because each character in the string is visited and processed at most twice (once pushed, once popped).
 * Space Complexity: O(1) auxiliary space since modifications and stack tracking happen entirely within the original string memory.
 * Why this approach: Using an explicit stack-via-pointer avoids dynamic memory allocation overhead and nested loops, making it vastly superior to repeatedly scanning and splicing the string.
 * Trade-off & Alternatives: A naive simulation using string shifts would yield an O(n²) time complexity due to frequent array reallocations; while this in-place pointer approach is optimal, it does permanently mutate the original input string, which could be an issue if immutability were required.
 */

char* resultingString(char* s) {
    int top = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if (top > 0) {
            int diff = abs(s[top - 1] - s[i]);
            if (diff == 1 || diff == 25) {
                top--;
                continue;
            }
        }
        s[top++] = s[i];
    }
    s[top] = '\0';
    return s;
}
