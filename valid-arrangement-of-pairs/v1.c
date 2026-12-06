/*
 * AnyPush — AI explanation
 * Problem: Valid Arrangement of Pairs (LeetCode Hard)
 *
 * Core Idea:
 * Treats the pairs as a directed Eulerian path problem. We coordinate compression via sorting and binary search to map arbitrary node values to dense integer IDs. Then, we build a flat-array adjacency list, find the proper starting node using in/out degree differentials, and compute the Eulerian path using Hierholzer's algorithm via an explicit stack.
 *
 * Complexity:
 * Time: O(E log E) dominated by sorting the node values for coordinate compression.
 * Space: O(E + V) to store the compressed graph structures, degrees, stack, and path buffers.
 *
 * Trade-off:
 * Using a flat-array adjacency list (head/to/next) instead of pointer-heavy structs minimizes memory overhead and avoids allocator fragmentation in C, which is critical for performance under strict constraints.
 *
 * Alternative/Naive Approach:
 * A naive backtracking DFS to find the path would cost O(E!) time and result in immediate Time Limit Exceeded. Recognizing this as an Eulerian path problem reduces the search space to linear time over the edge count.
 */

static int cmpInt(const void* a, const void* b) {
    int va = *(const int*)a;
    int vb = *(const int*)b;
    return (va > vb) - (va < vb);
}

static int lowerBound(const int* arr, int n, int target) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + ((hi - lo) >> 1);
        if (arr[mid] == target) 
            return mid;
        if (arr[mid] < target) 
            lo = mid + 1;
        else 
            hi = mid - 1;
    }
    return lo;
}

int** validArrangement(int** pairs, int pairsSize, int* pairsColSize, int* returnSize, int** returnColumnSizes) {
    int E = pairsSize;
    int* vals = (int*)malloc(2 * E * sizeof(int));
    for (int i = 0; i < E; i++) {
        vals[2 * i] = pairs[i][0];
        vals[2 * i + 1] = pairs[i][1];
    }

    qsort(vals, 2 * E, sizeof(int), cmpInt);

    int V = 0;
    for (int i = 0; i < 2 * E; i++)
        if (i == 0 || vals[i] != vals[i - 1])
            vals[V++] = vals[i];

    int* head = (int*)malloc(V * sizeof(int));
    int* to = (int*)malloc(E * sizeof(int));
    int* next = (int*)malloc(E * sizeof(int));
    int* inDeg = (int*)calloc(V, sizeof(int));
    int* outDeg = (int*)calloc(V, sizeof(int));
    memset(head, -1, V * sizeof(int));

    int startNode = 0;
    for (int i = 0; i < E; i++) {
        int u = lowerBound(vals, V, pairs[i][0]);
        int v = lowerBound(vals, V, pairs[i][1]);
        to[i] = v;
        next[i] = head[u];
        head[u] = i;
        outDeg[u]++;
        inDeg[v]++;
        startNode = u;
    }

    for (int i = 0; i < V; i++)
        if (outDeg[i] - inDeg[i] == 1) {
            startNode = i;
            break;
        }

    int* stk = (int*)malloc((E + 1) * sizeof(int));
    int* path = (int*)malloc((E + 1) * sizeof(int));
    int top = 0, pathLen = 0;

    stk[top++] = startNode;
    while (top > 0) {
        int u = stk[top - 1];
        if (head[u] != -1) {
            int e = head[u];
            head[u] = next[e];
            stk[top++] = to[e];
        } else {
            path[pathLen++] = u;
            top--;
        }
    }

    *returnSize = E;
    *returnColumnSizes = (int*)malloc(E * sizeof(int));
    int** ans = (int**)malloc(E * sizeof(int*));

    for (int i = 0; i < E; i++) {
        (*returnColumnSizes)[i] = 2;
        ans[i] = (int*)malloc(2 * sizeof(int));
        ans[i][0] = vals[path[E - i]];
        ans[i][1] = vals[path[E - 1 - i]];
    }

    free(vals);
    free(head);
    free(to);
    free(next);
    free(inDeg);
    free(outDeg);
    free(stk);
    free(path);

    return ans;
}
