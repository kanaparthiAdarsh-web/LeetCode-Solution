/*
 * AnyPush — AI explanation
 * Core Idea:
 * In a star graph, the center node is connected to every other node, meaning it must appear in every edge.
 * Since the problem guarantees a valid star graph with at least two edges, the center node is simply
 * the node shared between the first two edges. We just compare the two vertices of the first edge
 * against the vertices of the second edge to find the common one in constant time.
 *
 * Complexity:
 * - Time Complexity: O(1) because we only inspect the first two edges regardless of the graph size.
 * - Space Complexity: O(1) as no extra memory or data structures are allocated.
 *
 * Trade-off & Why This Approach Works:
 * Building an adjacency list or counting degrees would take O(V + E) time and extra space. This direct
 * inspection approach trades away unnecessary graph traversal for optimal performance, achieving the
 * theoretical minimum runtime possible.
 *
 * Learning Note:
 * A more naive approach would iterate through all edges to compute degree counts for every node.
 * While that would still run in linear O(E) time, it would waste unnecessary CPU cycles and memory
 * walking data we mathematically do not need to see.
 */

int findCenter(int** edges, int edgesSize, int* edgesColSize) {
    return((edges[0][0] == edges[1][0] || edges[0][0] == edges[1][1])? edges[0][0]:edges[0][1]);
}
