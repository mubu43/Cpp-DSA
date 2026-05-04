/*
 * Topological Sort (Kahn's algorithm, BFS based)
 *
 * Description: Produce a linear ordering of the vertices of a DAG such that
 *              for every edge u -> v, u appears before v. Kahn's algorithm
 *              does this by repeatedly removing vertices with in-degree 0
 *              and decrementing their neighbors' in-degrees.
 * Use cases:   Build systems, course prerequisites, package install order,
 *              spreadsheet recalculation order.
 * Time complexity: O(V + E).
 * Space complexity: O(V).
 *
 * Interview notes:
 *  - Only valid for DAGs. If the graph has a cycle, fewer than V vertices
 *    will ever reach in-degree 0; we use that as a runtime cycle check.
 *  - DFS-based topo sort (push vertices to a stack on the way back up) is
 *    the other classic approach.
 *  - Tie-breaking among in-degree-0 vertices is not specified; any valid
 *    order is acceptable.
 */

#include <iostream>

#define MAX_VERTICES 16

class Queue {
private:
    int data[MAX_VERTICES];
    int front;
    int rear;
    int count;

public:
    Queue() {
        front = 0;
        rear = 0;
        count = 0;
    }
    void enqueue(int value) {
        data[rear] = value;
        rear = (rear + 1) % MAX_VERTICES;
        count = count + 1;
    }
    int dequeue() {
        int value = data[front];
        front = (front + 1) % MAX_VERTICES;
        count = count - 1;
        return value;
    }
    bool isEmpty() {
        return count == 0;
    }
};

/*
 * topologicalSort
 *  Kahn's algorithm. Writes the order to `outputOrder` and returns the
 *  number of vertices that were placed; if the result is less than
 *  vertexCount, the graph has a cycle.
 *  Time complexity: O(V + E).
 */
int topologicalSort(int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES], int vertexCount,
                    int outputOrder[]) {
    int inDegree[MAX_VERTICES];

    // Compute in-degree for every vertex by scanning incoming edges.
    for (int v = 0; v < vertexCount; v = v + 1) {
        inDegree[v] = 0;
    }
    for (int u = 0; u < vertexCount; u = u + 1) {
        for (int v = 0; v < vertexCount; v = v + 1) {
            if (adjacencyMatrix[u][v] == 1) {
                inDegree[v] = inDegree[v] + 1;
            }
        }
    }

    // Seed the queue with every vertex that has no prerequisites.
    Queue queue;
    for (int v = 0; v < vertexCount; v = v + 1) {
        if (inDegree[v] == 0) {
            queue.enqueue(v);
        }
    }

    int placedCount = 0;
    while (!queue.isEmpty()) {
        int currentVertex = queue.dequeue();
        outputOrder[placedCount] = currentVertex;
        placedCount = placedCount + 1;

        // "Remove" currentVertex by decrementing every neighbor's in-degree.
        for (int neighbor = 0; neighbor < vertexCount; neighbor = neighbor + 1) {
            if (adjacencyMatrix[currentVertex][neighbor] == 1) {
                inDegree[neighbor] = inDegree[neighbor] - 1;
                if (inDegree[neighbor] == 0) {
                    queue.enqueue(neighbor);
                }
            }
        }
    }

    return placedCount;
}

// --- DEMO ---
int main() {
    // Course prerequisites:
    //   0 -> 1, 0 -> 2
    //   1 -> 3
    //   2 -> 3
    //   3 -> 4
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    for (int i = 0; i < MAX_VERTICES; i = i + 1) {
        for (int j = 0; j < MAX_VERTICES; j = j + 1) {
            adjacencyMatrix[i][j] = 0;
        }
    }

    int edges[][2] = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}};
    int edgeCount = 5;
    for (int i = 0; i < edgeCount; i = i + 1) {
        adjacencyMatrix[edges[i][0]][edges[i][1]] = 1;
    }

    int outputOrder[MAX_VERTICES];
    int placed = topologicalSort(adjacencyMatrix, 5, outputOrder);

    if (placed < 5) {
        std::cout << "graph has a cycle, no topological order exists" << std::endl;
    } else {
        std::cout << "topological order: ";
        for (int i = 0; i < placed; i = i + 1) {
            std::cout << outputOrder[i] << " ";
        }
        std::cout << std::endl;
    }

    return 0;
}
