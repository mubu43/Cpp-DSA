/*
 * Graph - Undirected (adjacency list)
 *
 * Description: A graph stored as an array of "neighbor lists". Each vertex
 *              owns a small heap-allocated array of the vertices it is
 *              connected to. Because the graph is undirected, every edge
 *              (u, v) is stored on both u's and v's neighbor lists.
 * Use cases:   Social networks, road maps, mesh connectivity, anywhere
 *              the relationship is symmetric.
 * Time complexity (V vertices, E edges):
 *              addVertex   -> amortized O(1) (occasional O(V) on grow)
 *              addEdge     -> amortized O(1) per direction
 *              removeEdge  -> O(deg(u) + deg(v))
 *              printGraph  -> O(V + E)
 * Space complexity: O(V + E).
 *
 * Interview notes:
 *  - Adjacency list is preferred for sparse graphs; adjacency matrix wins
 *    for dense graphs and O(1) edge-existence checks.
 *  - For undirected graphs, remember to remove the edge from both lists;
 *    forgetting the symmetric write is a classic bug.
 *  - Self-loops and parallel edges need explicit decisions; this version
 *    silently accepts both.
 */

#include <iostream>

class UndirectedGraph {
private:
    int** adjacencyLists;       // adjacencyLists[v] -> heap array of neighbors.
    int* neighborCounts;        // current number of neighbors per vertex.
    int* neighborCapacities;    // capacity of each per-vertex array.
    int vertexCount;
    int vertexCapacity;

    /*
     * growVertexArrays
     *  Double the top-level vertex arrays when we run out of room.
     *  Time complexity: O(V).
     */
    void growVertexArrays() {
        int newCapacity = vertexCapacity * 2;
        int** newLists = new int*[newCapacity];
        int* newCounts = new int[newCapacity];
        int* newCapacitiesArray = new int[newCapacity];

        // Copy the existing per-vertex pointers and counts.
        for (int i = 0; i < vertexCount; i = i + 1) {
            newLists[i] = adjacencyLists[i];
            newCounts[i] = neighborCounts[i];
            newCapacitiesArray[i] = neighborCapacities[i];
        }
        delete[] adjacencyLists;
        delete[] neighborCounts;
        delete[] neighborCapacities;
        adjacencyLists = newLists;
        neighborCounts = newCounts;
        neighborCapacities = newCapacitiesArray;
        vertexCapacity = newCapacity;
    }

    /*
     * appendNeighbor
     *  Push a neighbor index onto vertex `from`'s neighbor list, growing
     *  the per-vertex array if necessary.
     *  Time complexity: amortized O(1).
     */
    void appendNeighbor(int from, int to) {
        // Grow this vertex's neighbor array if it is full.
        if (neighborCounts[from] == neighborCapacities[from]) {
            int newCapacity = neighborCapacities[from] * 2;
            int* newArray = new int[newCapacity];
            for (int i = 0; i < neighborCounts[from]; i = i + 1) {
                newArray[i] = adjacencyLists[from][i];
            }
            delete[] adjacencyLists[from];
            adjacencyLists[from] = newArray;
            neighborCapacities[from] = newCapacity;
        }
        adjacencyLists[from][neighborCounts[from]] = to;
        neighborCounts[from] = neighborCounts[from] + 1;
    }

    /*
     * removeNeighbor
     *  Remove the first occurrence of `to` from `from`'s neighbor list,
     *  preserving order with a left-shift.
     *  Time complexity: O(deg(from)).
     */
    void removeNeighbor(int from, int to) {
        int targetIndex = -1;
        // Scan the neighbor list for the value to remove.
        for (int i = 0; i < neighborCounts[from]; i = i + 1) {
            if (adjacencyLists[from][i] == to) {
                targetIndex = i;
                break;
            }
        }
        if (targetIndex == -1) {
            return;
        }
        // Shift everything after it left by one.
        for (int i = targetIndex; i < neighborCounts[from] - 1; i = i + 1) {
            adjacencyLists[from][i] = adjacencyLists[from][i + 1];
        }
        neighborCounts[from] = neighborCounts[from] - 1;
    }

public:
    /*
     * Constructor
     *  Time complexity: O(initialCapacity).
     */
    UndirectedGraph() {
        vertexCapacity = 4;
        vertexCount = 0;
        adjacencyLists = new int*[vertexCapacity];
        neighborCounts = new int[vertexCapacity];
        neighborCapacities = new int[vertexCapacity];
    }

    /*
     * Destructor
     *  Free every per-vertex array, then the top-level arrays.
     *  Time complexity: O(V + E).
     */
    ~UndirectedGraph() {
        for (int i = 0; i < vertexCount; i = i + 1) {
            delete[] adjacencyLists[i];
        }
        delete[] adjacencyLists;
        delete[] neighborCounts;
        delete[] neighborCapacities;
    }

    /*
     * addVertex
     *  Add a new vertex (id is the next integer) and return its id.
     *  Time complexity: amortized O(1).
     */
    int addVertex() {
        if (vertexCount == vertexCapacity) {
            growVertexArrays();
        }
        // Each vertex starts with a small empty neighbor array.
        neighborCapacities[vertexCount] = 2;
        neighborCounts[vertexCount] = 0;
        adjacencyLists[vertexCount] = new int[neighborCapacities[vertexCount]];
        int newId = vertexCount;
        vertexCount = vertexCount + 1;
        return newId;
    }

    /*
     * addEdge
     *  Add an undirected edge between u and v.
     *  Time complexity: amortized O(1).
     */
    void addEdge(int u, int v) {
        // Reject ids outside the valid range.
        if (u < 0 || v < 0 || u >= vertexCount || v >= vertexCount) {
            std::cout << "addEdge(): invalid vertex id" << std::endl;
            return;
        }
        // Symmetric storage: write the edge on both endpoints' lists.
        appendNeighbor(u, v);
        appendNeighbor(v, u);
    }

    /*
     * removeEdge
     *  Remove the undirected edge between u and v.
     *  Time complexity: O(deg(u) + deg(v)).
     */
    void removeEdge(int u, int v) {
        if (u < 0 || v < 0 || u >= vertexCount || v >= vertexCount) {
            return;
        }
        removeNeighbor(u, v);
        removeNeighbor(v, u);
    }

    /*
     * printGraph
     *  Time complexity: O(V + E).
     */
    void printGraph() {
        for (int i = 0; i < vertexCount; i = i + 1) {
            std::cout << i << ": ";
            for (int j = 0; j < neighborCounts[i]; j = j + 1) {
                std::cout << adjacencyLists[i][j];
                if (j != neighborCounts[i] - 1) {
                    std::cout << ", ";
                }
            }
            std::cout << std::endl;
        }
    }

    int getVertexCount() {
        return vertexCount;
    }
};

// --- DEMO ---
int main() {
    UndirectedGraph graph;

    // Build five vertices labelled 0..4.
    for (int i = 0; i < 5; i = i + 1) {
        graph.addVertex();
    }

    // A small connected graph:
    //   0 - 1 - 2
    //   |       |
    //   3 ----- 4
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(0, 3);
    graph.addEdge(2, 4);
    graph.addEdge(3, 4);

    std::cout << "initial graph (undirected):" << std::endl;
    graph.printGraph();

    // Remove an edge and reprint.
    graph.removeEdge(2, 4);
    std::cout << "after removeEdge(2, 4):" << std::endl;
    graph.printGraph();

    return 0;
}
