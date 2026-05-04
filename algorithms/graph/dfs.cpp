/*
 * DFS - Depth-First Search (iterative, explicit stack)
 *
 * Description: Explore as deep as possible along each branch before
 *              backtracking. Implemented here with an explicit stack so
 *              the algorithm does not rely on language recursion.
 * Use cases:   Topological sort, cycle detection, strongly connected
 *              components, maze/puzzle solving, generating spanning trees.
 * Time complexity: O(V + E).
 * Space complexity: O(V) for visited + stack.
 *
 * Interview notes:
 *  - Iterative DFS produces a *different* visit order than the recursive
 *    version unless you push neighbors in reverse order, because the stack
 *    pops them in LIFO order.
 *  - Mark visited *on pop*, not on push, if you want each vertex visited
 *    exactly once but you also want consistent ordering. Marking on push
 *    works too but the demo here marks on pop and skips duplicates.
 */

#include <iostream>

#define MAX_VERTICES 16

class Stack {
private:
    int data[MAX_VERTICES * MAX_VERTICES]; // Generous buffer for repeated pushes.
    int topIndex;

public:
    Stack() {
        topIndex = 0;
    }
    /*
     * push / pop / isEmpty
     *  Standard array-backed stack; all O(1).
     */
    void push(int value) {
        data[topIndex] = value;
        topIndex = topIndex + 1;
    }
    int pop() {
        topIndex = topIndex - 1;
        return data[topIndex];
    }
    bool isEmpty() {
        return topIndex == 0;
    }
};

/*
 * dfs
 *  Run iterative DFS from `source` and print the visit order.
 *  Time complexity: O(V + E).
 */
void dfs(int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES], int vertexCount, int source) {
    bool visited[MAX_VERTICES];
    for (int i = 0; i < vertexCount; i = i + 1) {
        visited[i] = false;
    }

    Stack stack;
    stack.push(source);

    std::cout << "DFS from " << source << ": ";
    while (!stack.isEmpty()) {
        int currentVertex = stack.pop();
        // Skip vertices we have already processed (may have been pushed
        // multiple times from different neighbors).
        if (visited[currentVertex]) {
            continue;
        }
        visited[currentVertex] = true;
        std::cout << currentVertex << " ";

        // Push neighbors in reverse so the stack pops them in increasing order.
        for (int neighbor = vertexCount - 1; neighbor >= 0; neighbor = neighbor - 1) {
            if (adjacencyMatrix[currentVertex][neighbor] == 1 && !visited[neighbor]) {
                stack.push(neighbor);
            }
        }
    }
    std::cout << std::endl;
}

// --- DEMO ---
int main() {
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    for (int i = 0; i < MAX_VERTICES; i = i + 1) {
        for (int j = 0; j < MAX_VERTICES; j = j + 1) {
            adjacencyMatrix[i][j] = 0;
        }
    }

    // Same undirected graph used in bfs.cpp for easy comparison.
    int edges[][2] = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {4, 5}};
    int edgeCount = 6;
    for (int i = 0; i < edgeCount; i = i + 1) {
        int u = edges[i][0];
        int v = edges[i][1];
        adjacencyMatrix[u][v] = 1;
        adjacencyMatrix[v][u] = 1;
    }

    dfs(adjacencyMatrix, 6, 0);
    dfs(adjacencyMatrix, 6, 5);

    return 0;
}
