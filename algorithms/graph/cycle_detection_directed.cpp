/*
 * Cycle Detection in a Directed Graph (DFS three-color)
 *
 * Description: Walk the graph with DFS, marking every vertex as one of
 *              three states:
 *                WHITE  - never visited
 *                GRAY   - currently on the active DFS path
 *                BLACK  - fully processed
 *              An edge to a GRAY vertex (a "back edge") proves a cycle.
 * Use cases:   Detecting illegal dependencies (e.g., circular imports),
 *              validating DAGs before topological sort, deadlock detection.
 * Time complexity: O(V + E).
 * Space complexity: O(V) for the color array + recursion stack.
 *
 * Interview notes:
 *  - Two-color (visited / not-visited) is *not* enough for directed graphs:
 *    you would falsely report a cycle on cross edges. The third "currently
 *    on the active path" state is what makes this correct.
 *  - For undirected graphs, the analogous trick is to track the parent so
 *    you do not flag the edge you came in on.
 */

#include <iostream>

#define MAX_VERTICES 16

// Color states.
const int COLOR_WHITE = 0;
const int COLOR_GRAY  = 1;
const int COLOR_BLACK = 2;

/*
 * dfsHasCycle
 *  Recursive DFS that returns true as soon as a back edge is found.
 *  Time complexity: O(V + E) amortized over the whole graph.
 */
bool dfsHasCycle(int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES], int vertexCount,
                 int currentVertex, int colors[]) {
    colors[currentVertex] = COLOR_GRAY;     // Now on the active path.

    for (int neighbor = 0; neighbor < vertexCount; neighbor = neighbor + 1) {
        if (adjacencyMatrix[currentVertex][neighbor] != 1) {
            continue;
        }
        if (colors[neighbor] == COLOR_GRAY) {
            // Edge to a vertex already on our active path => back edge => cycle.
            return true;
        }
        if (colors[neighbor] == COLOR_WHITE) {
            // Unvisited; recurse and propagate any cycle found below.
            if (dfsHasCycle(adjacencyMatrix, vertexCount, neighbor, colors)) {
                return true;
            }
        }
        // BLACK neighbors are already fully processed; no cycle through them.
    }
    colors[currentVertex] = COLOR_BLACK;    // Done with this vertex.
    return false;
}

/*
 * hasCycle
 *  Public driver. Tries DFS from every still-WHITE vertex so disconnected
 *  components are also checked.
 *  Time complexity: O(V + E).
 */
bool hasCycle(int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES], int vertexCount) {
    int colors[MAX_VERTICES];
    for (int i = 0; i < vertexCount; i = i + 1) {
        colors[i] = COLOR_WHITE;
    }

    // Some graphs are forests of disconnected components; check each one.
    for (int i = 0; i < vertexCount; i = i + 1) {
        if (colors[i] == COLOR_WHITE) {
            if (dfsHasCycle(adjacencyMatrix, vertexCount, i, colors)) {
                return true;
            }
        }
    }
    return false;
}

/*
 * setEdges
 *  Helper to clear and populate a directed adjacency matrix from a list.
 */
void setEdges(int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES],
              int edges[][2], int edgeCount) {
    for (int i = 0; i < MAX_VERTICES; i = i + 1) {
        for (int j = 0; j < MAX_VERTICES; j = j + 1) {
            adjacencyMatrix[i][j] = 0;
        }
    }
    for (int i = 0; i < edgeCount; i = i + 1) {
        adjacencyMatrix[edges[i][0]][edges[i][1]] = 1;
    }
}

// --- DEMO ---
int main() {
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];

    // Graph 1: a DAG.
    //   0 -> 1 -> 2
    //        |
    //        v
    //        3
    int dagEdges[][2] = {{0, 1}, {1, 2}, {1, 3}};
    setEdges(adjacencyMatrix, dagEdges, 3);
    std::cout << "graph 1 (DAG) hasCycle = "
              << (hasCycle(adjacencyMatrix, 4) ? "true" : "false") << std::endl;

    // Graph 2: cycle 0 -> 1 -> 2 -> 0.
    int cycleEdges[][2] = {{0, 1}, {1, 2}, {2, 0}};
    setEdges(adjacencyMatrix, cycleEdges, 3);
    std::cout << "graph 2 (cycle) hasCycle = "
              << (hasCycle(adjacencyMatrix, 3) ? "true" : "false") << std::endl;

    return 0;
}
