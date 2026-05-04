/*
 * BFS - Breadth-First Search (iterative, explicit queue)
 *
 * Description: Explore a graph layer by layer from a source vertex. Visit
 *              the source, then all its direct neighbors, then their
 *              neighbors, and so on. Uses an explicit queue rather than
 *              recursion so the order of exploration is obvious.
 * Use cases:   Shortest path in unweighted graphs, layer/level analyses,
 *              connected-component discovery, web crawling, peer-to-peer
 *              network broadcasting.
 * Time complexity: O(V + E).
 * Space complexity: O(V) for the visited array and the queue.
 *
 * Interview notes:
 *  - Mark each vertex *as it is enqueued*, not when dequeued, otherwise
 *    you may enqueue the same vertex multiple times.
 *  - In an unweighted graph, BFS gives shortest paths in number of edges.
 *  - For weighted graphs you need Dijkstra (non-negative) or Bellman-Ford.
 */

#include <iostream>

// To stay self-contained, this file uses a fixed-size adjacency matrix.
// For real code you would reuse the Graph class from data_structures/.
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
    /*
     * enqueue / dequeue / isEmpty
     *  Standard circular-buffer queue, all O(1).
     */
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
 * bfs
 *  Run BFS from `source` and print the visit order.
 *  Parameters:
 *    adjacencyMatrix - V x V array; 1 means edge, 0 means no edge.
 *    vertexCount     - number of vertices in the graph.
 *    source          - vertex to start from.
 *  Time complexity: O(V + E).
 */
void bfs(int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES], int vertexCount, int source) {
    bool visited[MAX_VERTICES];
    // Mark every vertex as unvisited up front.
    for (int i = 0; i < vertexCount; i = i + 1) {
        visited[i] = false;
    }

    Queue queue;
    // Enqueue the source and mark it visited *now* (key correctness detail).
    queue.enqueue(source);
    visited[source] = true;

    std::cout << "BFS from " << source << ": ";
    while (!queue.isEmpty()) {
        int currentVertex = queue.dequeue();
        std::cout << currentVertex << " ";

        // Walk neighbors in increasing index order for deterministic output.
        for (int neighbor = 0; neighbor < vertexCount; neighbor = neighbor + 1) {
            if (adjacencyMatrix[currentVertex][neighbor] == 1 && !visited[neighbor]) {
                // Mark on enqueue, not on dequeue, to avoid duplicates in the queue.
                visited[neighbor] = true;
                queue.enqueue(neighbor);
            }
        }
    }
    std::cout << std::endl;
}

// --- DEMO ---
int main() {
    // Undirected graph:
    //   0 - 1
    //   |   |
    //   2 - 3 - 4
    //           |
    //           5
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    for (int i = 0; i < MAX_VERTICES; i = i + 1) {
        for (int j = 0; j < MAX_VERTICES; j = j + 1) {
            adjacencyMatrix[i][j] = 0;
        }
    }

    int edges[][2] = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {4, 5}};
    int edgeCount = 6;
    for (int i = 0; i < edgeCount; i = i + 1) {
        int u = edges[i][0];
        int v = edges[i][1];
        adjacencyMatrix[u][v] = 1;
        adjacencyMatrix[v][u] = 1;
    }

    bfs(adjacencyMatrix, 6, 0);
    bfs(adjacencyMatrix, 6, 5);

    return 0;
}
