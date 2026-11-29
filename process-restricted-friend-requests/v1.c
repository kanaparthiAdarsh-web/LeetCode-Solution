/*
 * AnyPush — AI explanation
 * This solution uses Disjoint Set Union (DSU) with path compression and union by rank to manage dynamic friend groups. For each friend request, we identify the root representatives of both individuals. If they are not already connected, we check *all* existing restrictions to ensure that merging their groups would not unite a restricted pair. If no restriction is violated, the union is performed.
 * Time Complexity: O(N + Q * R * α(N)), where α is the inverse Ackermann function, due to DSU operations and iterating R restrictions for each of Q requests.
 * Space Complexity: O(N + Q) for DSU structures and the result array.
 * This approach is well-suited because DSU provides near-constant time connectivity checks. The simplicity of iterating restrictions, while O(R) per request, is a practical trade-off given the problem constraints (N, Q, R <= 1000).
 * The main bottleneck is the repeated check of all restrictions; a more optimized restriction lookup could improve performance if R were significantly larger.
 */

static int find(int* parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

bool* friendRequests(int n, int** restrictions, int restrictionsSize, int* restrictionsColSize, int** requests, int requestsSize, int* requestsColSize, int* returnSize) {
    *returnSize = requestsSize;
    bool* res = (bool*)malloc(requestsSize * sizeof(bool));
    int* parent = (int*)malloc(n * sizeof(int));
    int* rank = (int*)calloc(n, sizeof(int));

    for (int i = 0; i < n; parent[i] = i,i++);

    for (int i = 0; i < requestsSize; i++) {
        int ru = find(parent, requests[i][0]);
        int rv = find(parent, requests[i][1]);

        if (ru == rv) {
            res[i] = true;
            continue;
        }

        bool valid = true;
        for (int j = 0; j < restrictionsSize; j++) {
            int rx = find(parent, restrictions[j][0]);
            int ry = find(parent, restrictions[j][1]);
            if ((rx == ru && ry == rv) || (rx == rv && ry == ru)) {
                valid = false;
                break;
            }
        }

        if (valid) {
            if (rank[ru] < rank[rv])
                parent[ru] = rv;
            else 
                if (rank[ru] > rank[rv])
                    parent[rv] = ru;
                else {
                    parent[rv] = ru;
                    rank[ru]++;
                }
            res[i] = true;
        } else
            res[i] = false;
    }

    free(parent);
    free(rank);
    return res;
}
