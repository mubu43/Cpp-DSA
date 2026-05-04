/*
 * Graph - Directed (adjacency list)
 *
 * Description: Same shape as the undirected version, but each edge is stored
 *              only on the source vertex's neighbor list. Edge (u, v) means
 *              "you can go from u to v", not the other way around.
 * Use cases:   Web links, dependency graphs, state machines, any "follows"
 *              or "imports" relationship.
 * Time complexity (V vertices, E edges):
 *              addVertex   -> amortized O(1)
 *              addEdge     -> amortized O(1)
 *              removeEdge  -> O(deg(u))
 *              printGraph  -> O(V + E)
 * Space complexity: O(V + E).
 *
 * Interview notes:
 *  - Cycle detection differs between directed (DFS with three-color
 *    marking) and undirected (DFS tracking the parent) graphs. Be precise
 *    when asked.
 *  - For dense graphs an adjacency matrix can be faster, but uses O(V^2)
 *    memory regardless of how few edges you have.
 */

#include <iostream>

class DirectedGraph {
private:
    int** adjacencyLists;
    int* neighborCounts;
    int* neighborCapacities;
    int vertexCount;
    int vertexCapacity;

    /*
     * growVertexArrays
     *  Time complexity: O(V).
     */
    void growVertexArrays() {
        int newCapacity = vertexCapacity * 2;
        int** newLists = new int*[newCapacity];
        int* newCounts = new int[newCapacity];
        int* newCapacitiesArray = new int[newCapacity];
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
     *  Time complexity: amortized O(1).
     */
    void appendNeighbor(int from, int to) {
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

public:
    DirectedGraph() {
        vertexCapacity = 4;
        vertexCount = 0;
        adjacencyLists = new int*[vertexCapacity];
        neighborCounts = new int[vertexCapacity];
        neighborCapacities = new int[vertexCapacity];
    }

    ~DirectedGraph() {
        for (int i = 0; i < vertexCount; i = i + 1) {
            delete[] adjacencyLists[i];
        }
        delete[] adjacencyLists;
        delete[] neighborCounts;
        delete[] neighborCapacities;
    }

    /*
     * addVertex
     *  Time complexity: amortized O(1).
     */
    int addVertex() {
        if (vertexCount == vertexCapacity) {
            growVertexArrays();
        }
        neighborCapacities[vertexCount] = 2;
        neighborCounts[vertexCount] = 0;
        adjacencyLists[vertexCount] = new int[neighborCapacities[vertexCount]];
        int newId = vertexCount;
        vertexCount = vertexCount + 1;
        return newId;
    }

    /*
     * addEdge (u -> v)
     *  Time complexity: amortized O(1).
     */
    void addEdge(int u, int v) {
        if (u < 0 || v < 0 || u >= vertexCount || v >= vertexCount) {
            std::cout << "addEdge(): invalid vertex id" << std::endl;
            return;
        }
        // Directed graph: store only on the source's list.
        appendNeighbor(u, v);
    }

    /*
     * removeEdge (u -> v)
     *  Time complexity: O(deg(u)).
     */
    void removeEdge(int u, int v) {
        if (u < 0 || u >= vertexCount) {
            return;
        }
        int targetIndex = -1;
        for (int i = 0; i < neighborCounts[u]; i = i + 1) {
            if (adjacencyLists[u][i] == v) {
                targetIndex = i;
                break;
            }
        }
        if (targetIndex == -1) {
            return;
        }
        // Left-shift the rest of the array to fill the gap.
        for (int i = targetIndex; i < neighborCounts[u] - 1; i = i + 1) {
            adjacencyLists[u][i] = adjacencyLists[u][i + 1];
        }
        neighborCounts[u] = neighborCounts[u] - 1;
    }

    /*
     * printGraph
     *  Time complexity: O(V + E).
     */
    void printGraph() {
        for (int i = 0; i < vertexCount; i = i + 1) {
            std::cout << i << " -> ";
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
    DirectedGraph graph;

    for (int i = 0; i < 4; i = i + 1) {
        graph.addVertex();
    }

    // Edges: 0 -> 1 -> 2, 0 -> 2, 2 -> 3, 3 -> 0 (a cycle).
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(0, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 0);

    std::cout << "initial graph (directed):" << std::endl;
    graph.printGraph();

    graph.removeEdge(0, 2);
    std::cout << "after removeEdge(0, 2):" << std::endl;
    graph.printGraph();

    return 0;
}
