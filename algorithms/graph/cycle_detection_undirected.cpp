/*
 * Cycle Detection in an Undirected Graph (DFS with parent tracking)
 *
 * Description: Run DFS and pass each call its predecessor in the DFS tree
 *              as `parentVertex`. If you encounter a visited neighbor that
 *              is *not* the parent, you have found a back edge that closes
 *              a cycle.
 * Use cases:   Validating tree structures, detecting redundant connections
 *              in network topologies, union-find can do it too but DFS is
 *              friendlier when the graph is already in adjacency form.
 * Time complexity: O(V + E).
 * Space complexity: O(V).
 *
 * Interview notes:
 *  - Without parent tracking, every undirected edge looks like a back edge
 *    because each edge is stored twice (u->v and v->u).
 *  - Watch out for parallel edges; they form a 2-cycle and most DFS-based
 *    detectors will (correctly) flag them.
 */

#include <iostream>

#define MAX_VERTICES 16

/*
 * dfsHasCycle
 *  Recursive DFS that ignores the edge back to its parent.
 *  Time complexity: O(V + E) amortized.
 */
bool dfsHasCycle(int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES], int vertexCount,
                 int currentVertex, int parentVertex, bool visited[]) {
    visited[currentVertex] = true;

    for (int neighbor = 0; neighbor < vertexCount; neighbor = neighbor + 1) {
        if (adjacencyMatrix[currentVertex][neighbor] != 1) {
            continue;
        }
        if (!visited[neighbor]) {
            // Recurse, propagating the cycle decision upward.
            if (dfsHasCycle(adjacencyMatrix, vertexCount, neighbor,
                            currentVertex, visited)) {
                return true;
            }
        } else if (neighbor != parentVertex) {
            // Visited neighbor that is not the immediate parent -> cycle.
            return true;
        }
    }
    return false;
}

/*
 * hasCycle
 *  Driver that handles disconnected components.
 *  Time complexity: O(V + E).
 */
bool hasCycle(int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES], int vertexCount) {
    bool visited[MAX_VERTICES];
    for (int i = 0; i < vertexCount; i = i + 1) {
        visited[i] = false;
    }

    for (int i = 0; i < vertexCount; i = i + 1) {
        if (!visited[i]) {
            // -1 marks "no parent yet" for the root of this component.
            if (dfsHasCycle(adjacencyMatrix, vertexCount, i, -1, visited)) {
                return true;
            }
        }
    }
    return false;
}

/*
 * setEdges
 *  Helper to clear and populate an undirected adjacency matrix.
 */
void setEdges(int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES],
              int edges[][2], int edgeCount) {
    for (int i = 0; i < MAX_VERTICES; i = i + 1) {
        for (int j = 0; j < MAX_VERTICES; j = j + 1) {
            adjacencyMatrix[i][j] = 0;
        }
    }
    for (int i = 0; i < edgeCount; i = i + 1) {
        int u = edges[i][0];
        int v = edges[i][1];
        adjacencyMatrix[u][v] = 1;
        adjacencyMatrix[v][u] = 1;
    }
}

// --- DEMO ---
int main() {
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];

    // Graph 1: a tree (no cycle).
    //     0 - 1
    //     |
    //     2 - 3
    int treeEdges[][2] = {{0, 1}, {0, 2}, {2, 3}};
    setEdges(adjacencyMatrix, treeEdges, 3);
    std::cout << "graph 1 (tree) hasCycle = "
              << (hasCycle(adjacencyMatrix, 4) ? "true" : "false") << std::endl;

    // Graph 2: includes a 0-1-2-0 triangle.
    int cycleEdges[][2] = {{0, 1}, {1, 2}, {2, 0}, {2, 3}};
    setEdges(adjacencyMatrix, cycleEdges, 4);
    std::cout << "graph 2 (with cycle) hasCycle = "
              << (hasCycle(adjacencyMatrix, 4) ? "true" : "false") << std::endl;

    return 0;
}
