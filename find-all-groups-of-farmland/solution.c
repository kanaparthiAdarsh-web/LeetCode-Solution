/*
 * AnyPush — AI explanation
 * Problem: LeetCode 1992 - Find All Groups of Farmland
 * Language: C
 *
 * Approach:
 * We scan the grid for the top-left corner of each farmland rectangle—identified as
 * a '1' with no adjacent farmland to its top or left. From each top-left corner,
 * we expand downward and rightward to find the bottom-right corner, taking
 * advantage of the problem guarantee that all farmland groups form disjoint rectangles.
 *
 * Complexity:
 */

int** findFarmland(int** land, int landSize, int* landColSize, int* returnSize, int** returnColumnSizes) {
    int m = landSize, n = landColSize[0];
    int cap = (m * n + 1) / 2;
    int** res = (int**)malloc(cap * sizeof(int*));
    *returnColumnSizes = (int*)malloc(cap * sizeof(int));
    int count = 0;

    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++)
            if (land[r][c] == 1 && (r == 0 || land[r - 1][c] == 0) && (c == 0 || land[r][c - 1] == 0)) {
                int r2 = r, c2 = c;
                while (r2 + 1 < m && land[r2 + 1][c] == 1) 
                    r2++;
                while (c2 + 1 < n && land[r][c2 + 1] == 1) 
                    c2++;

                int* rect = (int*)malloc(4 * sizeof(int));
                rect[0] = r;
                rect[1] = c;
                rect[2] = r2;
                rect[3] = c2;

                res[count] = rect;
                (*returnColumnSizes)[count] = 4;
                count++;
                c = c2;
            }
    *returnSize = count;
    return res;
}
