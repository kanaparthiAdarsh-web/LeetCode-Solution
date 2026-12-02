/*
 * AnyPush — AI explanation
 * Problem: Smallest String With Swaps (LeetCode Medium)
 * Language: C
 *
 * Approach:
 * This solution uses a Disjoint Set Union (DSU) with path compression and union by rank
 * to group indices that can be freely interchanged via the given swap pairs.
 * Once connected components are identified, we tally the character frequencies within each
 * component and reconstruct the string by placing the smallest available characters back
 * into their sorted component positions.
 *
 * Complexity:
 * - Time: O(N alpha(N) + M + N sigma), where N is string length and M is the number of pairs.
 *   Each DSU operation is nearly constant, and sorting characters per component takes linear time.
 * - Space: O(N + sigma * C), where C is the number of components and sigma is the alphabet size (26).
 *   Allocations scale linearly with the input size for tracking DSU trees and frequency buckets.
 *
 * Trade-offs:
 * Using DSU is optimal because it directly models the transitive nature of swaps (if a can
 * swap with b, and b with c, all three form an equivalence class). A naive BFS or DFS
 * traversal over the adjacency list would risk deep call stacks or redundant checks,
 * whereas DSU flattens the connectivity structure cleanly in nearly linear time.
 *
 * Room for Improvement:
 * The component ID mapping and dynamic frequency count allocations add pointer overhead
 * and multiple passes. A simpler alternative could sort indices directly within dynamically
 * allocated lists per component, though that would increase memory fragmentation and
 * worst-case sorting overhead compared to the current O(sigma) frequency bucket approach.
 */

static int find(int* parent, int x) {
    while (parent[x] != x)
        parent[x] = parent[parent[x]],x = parent[x];
    return x;
}

static void unite(int* parent, int* rank, int a, int b) {
    int ra = find(parent, a);
    int rb = find(parent, b);
    if (ra == rb) 
        return;

    if (rank[ra] < rank[rb])
        parent[ra] = rb;
    else    
        if (rank[ra] > rank[rb])
            parent[rb] = ra;
    else
        parent[rb] = ra,rank[ra]++;
}

char* smallestStringWithSwaps(char* s, int** pairs, int pairsSize, int* pairsColSize) {
    int n = strlen(s);
    if (pairsSize == 0 || n <= 1) return s;

    int* parent = (int*)malloc(n * sizeof(int));
    int* rank = (int*)calloc(n, sizeof(int));
    for (int i = 0; i < n; parent[i] = i,i++);
    for (int i = 0; i < pairsSize; unite(parent, rank, pairs[i][0], pairs[i][1]),i++);
    

    int* compId = (int*)malloc(n * sizeof(int));
    memset(compId, -1, n * sizeof(int));
    int numComps = 0;

    for (int i = 0; i < n; i++) {
        int r = find(parent, i);
        if (compId[r] == -1)
            compId[r] = numComps++;
    }

    int (*counts)[26] = (int (*)[26])calloc(numComps, sizeof(int[26]));
    int* ptr = (int*)calloc(numComps, sizeof(int));

    for (int i = 0; i < n; i++) {
        int cid = compId[find(parent, i)];
        counts[cid][s[i] - 'a']++;
    }

    for (int i = 0; i < n; i++) {
        int cid = compId[find(parent, i)];
        while (counts[cid][ptr[cid]] == 0)
            ptr[cid]++;
        s[i] = 'a' + ptr[cid];
        counts[cid][ptr[cid]]--;
    }

    free(parent);
    free(rank);
    free(compId);
    free(counts);
    free(ptr);

    return s;
}
