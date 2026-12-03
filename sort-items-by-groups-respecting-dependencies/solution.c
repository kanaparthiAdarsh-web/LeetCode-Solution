/*
 * AnyPush — AI explanation
 * This solution solves the Sort Items by Groups problem using a two-level topological sort implemented via Depth-First Search.
 * The core idea is to first assign unique groups to ungrouped items, build adjacency structures to link groups and items,
 * and then perform DFS at both the group level and the item level to satisfy all intra-group and inter-group dependencies.
 * Time complexity is O(V + E) and space complexity is O(V + E) because every item, group, and dependency edge is visited
 * a constant number of times. This approach is ideal here because it elegantly handles unassigned items (group -1) by treating
 * them as singleton groups while naturally detecting cycles via recursion state tracking. A more naive attempt might have tried
 * flattening the problem into a massive single-level graph, which would fail to enforce the strict contiguous group constraint
 * or explode in complexity; however, this custom linked-list adjacency representation in C, while memory-efficient, increases
 * boilerplate and pointer tracking compared to high-level language collections.
 */

static bool dfsItem(int v, const int* grp, int** beforeItems, const int* beforeItemsColSize,char* itemState, int* ans, int* returnSize) {
    if (itemState[v] == 1) 
        return false;
    if (itemState[v] == 2) 
        return true;

    itemState[v] = 1;
    for (int j = 0; j < beforeItemsColSize[v]; j++) {
        int u = beforeItems[v][j];
        if (grp[u] == grp[v] && !dfsItem(u, grp, beforeItems,beforeItemsColSize, itemState, ans, returnSize))
            return false;
    }
    itemState[v] = 2;
    ans[(*returnSize)++] = v;
    return true;
}

static bool dfsGroup(int g, const int* grp, const int* grpHead, const int* grpNext,int** beforeItems, const int* beforeItemsColSize,char* groupState, char* itemState, int* ans, int* returnSize) {
    if (groupState[g] == 1) 
        return false;
    if (groupState[g] == 2) 
        return true;

    groupState[g] = 1;
    for (int v = grpHead[g]; v != -1; v = grpNext[v])
        for (int j = 0; j < beforeItemsColSize[v]; j++) {
            int gu = grp[beforeItems[v][j]];
            if (gu != g && !dfsGroup(gu, grp, grpHead, grpNext, beforeItems, beforeItemsColSize,groupState, itemState, ans, returnSize))
                return false;
        }

    for (int v = grpHead[g]; v != -1; v = grpNext[v])
        if (!dfsItem(v, grp, beforeItems, beforeItemsColSize, itemState, ans,returnSize))
            return false;
    groupState[g] = 2;
    return true;
}

int* sortItems(int n, int m, int* group, int groupSize, int** beforeItems,int beforeItemsSize, int* beforeItemsColSize, int* returnSize) {
    int* ans = (int*)malloc((n > 0 ? n : 1) * sizeof(int));
    int* grp = (int*)malloc(n * sizeof(int));
    int totalGroups = m;

    for (int i = 0; i < n; i++)
        grp[i] = (group[i] == -1) ? totalGroups++ : group[i];

    int* grpHead = (int*)malloc(totalGroups * sizeof(int));
    int* grpNext = (int*)malloc(n * sizeof(int));
    memset(grpHead, -1, totalGroups * sizeof(int));

    for (int i = n - 1; i >= 0; i--) {
        grpNext[i] = grpHead[grp[i]];
        grpHead[grp[i]] = i;
    }

    char* groupState = (char*)calloc(totalGroups, 1);
    char* itemState = (char*)calloc(n, 1);
    *returnSize = 0;

    for (int g = 0; g < totalGroups; g++)
        if (!dfsGroup(g, grp, grpHead, grpNext, beforeItems, beforeItemsColSize,groupState, itemState, ans, returnSize)){
            *returnSize = 0;
            break;
        }

    free(grp);
    free(grpHead);
    free(grpNext);
    free(groupState);
    free(itemState);
    return ans;
}
