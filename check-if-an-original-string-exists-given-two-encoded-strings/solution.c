/*
 * AnyPush — AI explanation
 * Problem: LeetCode 2065 / Check if an Original String Exists Given Two Encoded Strings (Hard)
 * Approach: Depth-First Search with Memoization. Instead of expanding wildcard digits
 * into actual string lengths (which causes exponential blowups due to overlapping choices
 */

static unsigned char seen[41][41][2001];
static const char *a, *b;
static int n, m;

static bool digit(char c) { 
    return c >= '1' && c <= '9'; 
}

static bool dfs(int i, int j, int d) {
    if (d < -1000 || d > 1000) 
        return false;
    if (i == n && j == m) 
        return d == 0;
    if (seen[i][j][d + 1000]) 
        return false;
    seen[i][j][d + 1000] = 1;
    int val = 0;
for (int k = i; k < n && k < i + 3 && digit(a[k]); ++k) { 
        val = val * 10 + a[k] - '0'; 
        if (dfs(k + 1, j, d + val)) 
            return true; 
    }
    val = 0;
    for (int k = j; k < m && k < j + 3 && digit(b[k]); ++k) {
        val = val * 10 + b[k] - '0';
        if (dfs(i, k + 1, d - val)) 
            return true;

    }
    if (d > 0 && j < m && !digit(b[j]) && dfs(i, j + 1, d - 1)) 
        return true;
    if (d < 0 && i < n && !digit(a[i]) && dfs(i + 1, j, d + 1)) 
        return true;
    if (d == 0 && i < n && j < m && a[i] == b[j] && !digit(a[i]) && dfs(i + 1, j + 1, 0)) 
        return true;
    return false;

}

bool possiblyEquals(char* s1, char* s2) {
    a = s1; b = s2;
    n = strlen(a); m = strlen(b);
    memset(seen, 0, sizeof(seen));
    return dfs(0, 0, 0);

}
