/*
 * Dijkstra's Shortest Path
 *
 * Description: Compute the shortest distance from a source vertex to every
 *              other vertex in a graph with non-negative edge weights.
 *              Maintains a tentative distance for each vertex and repeatedly
 *              picks the unsettled vertex with the smallest tentative
 *              distance to "settle" next, then relaxes its outgoing edges.
 * Use cases:   GPS routing, network packet routing, social-graph distance,
 *              any single-source shortest-path problem with non-negative
 *              weights.
 * Time complexity:
 *              With this O(V) "scan for min" implementation: O(V^2)
 *              With a binary heap and adjacency lists: O((V + E) log V)
 * Space complexity: O(V).
 *
 * Interview notes:
 *  - Negative edge weights break Dijkstra. Use Bellman-Ford in that case.
 *  - The greedy "always settle the closest unsettled vertex" choice is
 *    correct precisely because non-negative weights mean we cannot find
 *    a shorter detour later.
 *  - For dense graphs the O(V^2) version can be faster than the heap one.
 */

#include <iostream>

#define MAX_VERTICES 16
const int INFINITY_DISTANCE = 1000000000;  // Sentinel for "unreachable".

/*
 * findClosestUnsettled
 *  Return the unsettled vertex with the smallest tentative distance,
 *  or -1 if none remains.
 *  Time complexity: O(V).
 */
int findClosestUnsettled(int distances[], bool settled[], int vertexCount) {
    int bestVertex = -1;
    int bestDistance = INFINITY_DISTANCE;
    for (int i = 0; i < vertexCount; i = i + 1) {
        if (!settled[i] && distances[i] < bestDistance) {
            bestDistance = distances[i];
            bestVertex = i;
        }
    }
    return bestVertex;
}

/*
 * dijkstra
 *  Compute shortest distances from `source` to every vertex.
 *  Parameters:
 *    weightMatrix - V x V; 0 means no edge, positive means weight.
 *    vertexCount  - number of vertices.
 *    source       - starting vertex.
 *    distances    - output array (must have at least vertexCount slots).
 *  Time complexity: O(V^2).
 */
void dijkstra(int weightMatrix[MAX_VERTICES][MAX_VERTICES], int vertexCount,
              int source, int distances[]) {
    bool settled[MAX_VERTICES];

    // Initialize every vertex as unsettled and at "infinite" tentative distance.
    for (int i = 0; i < vertexCount; i = i + 1) {
        distances[i] = INFINITY_DISTANCE;
        settled[i] = false;
    }
    distances[source] = 0;

    // Settle one vertex per outer iteration.
    for (int step = 0; step < vertexCount; step = step + 1) {
        int currentVertex = findClosestUnsettled(distances, settled, vertexCount);
        // No remaining reachable vertex; remaining distances are correct (infinite).
        if (currentVertex == -1) {
            break;
        }
        settled[currentVertex] = true;

        // Relax every outgoing edge from currentVertex.
        for (int neighbor = 0; neighbor < vertexCount; neighbor = neighbor + 1) {
            int edgeWeight = weightMatrix[currentVertex][neighbor];
            if (edgeWeight > 0 && !settled[neighbor]) {
                int candidateDistance = distances[currentVertex] + edgeWeight;
                // Only overwrite if going through currentVertex is strictly better.
                if (candidateDistance < distances[neighbor]) {
                    distances[neighbor] = candidateDistance;
                }
            }
        }
    }
}

// --- DEMO ---
int main() {
    // Weighted undirected graph:
    //
    //   0 --1-- 1 --2-- 2
    //   |       |       |
    //   4       3       5
    //   |       |       |
    //   3 --2-- 4 --1-- 5
    int weightMatrix[MAX_VERTICES][MAX_VERTICES];
    for (int i = 0; i < MAX_VERTICES; i = i + 1) {
        for (int j = 0; j < MAX_VERTICES; j = j + 1) {
            weightMatrix[i][j] = 0;
        }
    }

    int edges[][3] = {
        {0, 1, 1}, {1, 2, 2}, {0, 3, 4}, {1, 4, 3},
        {2, 5, 5}, {3, 4, 2}, {4, 5, 1}
    };
    int edgeCount = 7;
    for (int i = 0; i < edgeCount; i = i + 1) {
        int u = edges[i][0];
        int v = edges[i][1];
        int weight = edges[i][2];
        weightMatrix[u][v] = weight;
        weightMatrix[v][u] = weight;
    }

    int distances[MAX_VERTICES];
    dijkstra(weightMatrix, 6, 0, distances);

    std::cout << "shortest distances from vertex 0:" << std::endl;
    for (int i = 0; i < 6; i = i + 1) {
        std::cout << "  to " << i << " = ";
        if (distances[i] == INFINITY_DISTANCE) {
            std::cout << "unreachable" << std::endl;
        } else {
            std::cout << distances[i] << std::endl;
        }
    }

    return 0;
}
