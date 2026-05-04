**Project: Data Structures & Algorithms in C++ — Learning Reference**

A single-repository collection of standalone C++ implementations of common data structures and algorithms, written for clarity and learning rather than production use. Every file is self-contained with a `main()` demo at the bottom that exercises the implementation with printed output, so each file compiles and runs independently.

**Style rules Copilot must follow throughout:**
- C++11 only, no templates, no member initializer lists, no smart pointers, no STL containers in the implementations themselves
- Constructors initialize members in the body using `=` assignments
- All data stored in plain arrays or raw pointers with explicit `new`/`delete`
- No operator overloading, no move semantics, no `auto` keyword
- Every function has a comment block explaining what it does, its parameters, return value, and time complexity
- Every non-trivial line of logic has an inline comment explaining the reasoning
- Prefer readable variable names (`currentNode`, `parentIndex`) over terse ones (`cur`, `p`)

**Data Structures to implement:**

- **Dynamic Array** — heap-allocated array that doubles capacity on overflow; covers `push`, `pop`, `get`, `resize`
- **Stack** — array-backed; covers `push`, `pop`, `peek`, `isEmpty`
- **Queue** — circular array-backed; covers `enqueue`, `dequeue`, `peek`, `isFull`
- **Linked List** — singly linked with `head` pointer; covers `insertFront`, `insertEnd`, `deleteNode`, `search`, `reverse`, `printList`
- **Doubly Linked List** — adds `prev` pointer; covers same operations plus `insertAfter`
- **Binary Search Tree** — node structs with `left`/`right` pointers; covers `insert`, `search`, `delete`, `inorder`/`preorder`/`postorder` traversal, `findMin`, `findMax`
- **Min Heap / Max Heap** — array-backed; covers `insert`, `extractMin`/`extractMax`, `heapifyUp`, `heapifyDown`, `buildHeap`
- **Priority Queue** — built on top of the heap implementation above
- **Hash Map** — fixed-size array of linked list chains (chaining collision resolution); covers `put`, `get`, `remove`, `hash` function
- **Graph** — adjacency list using arrays of arrays; covers `addVertex`, `addEdge`, `removeEdge`, `printGraph`; separate implementations for directed and undirected

**Algorithms to implement (each in its own file):**

*Sorting* — Bubble, Selection, Insertion, Merge, Quick, Heap sort; each file shows the array before and after, and prints step count

*Searching* — Linear search, Binary search (iterative and recursive)

*Graph algorithms* — BFS and DFS (iterative with explicit stack/queue, not recursion), Dijkstra's shortest path, cycle detection in directed and undirected graphs, topological sort

*Tree algorithms* — Level-order traversal, height of tree, lowest common ancestor, check if BST is balanced, diameter of a tree

*Array/String classics* — Two-pointer technique, sliding window, Kadane's algorithm (max subarray), binary search on answer pattern, Dutch national flag problem (3-way partition)

*Recursion & Backtracking* — Fibonacci (naive and memoized with a plain array cache), N-Queens, generate all subsets, generate all permutations

**File and documentation structure every file must follow:**
```
/*
 * [Data Structure / Algorithm Name]
 *
 * Description: What this is and the core idea behind it
 * Use cases:   When you would reach for this in practice
 * Time complexity:  Operation-by-operation breakdown
 * Space complexity: Overall
 *
 * Interview notes: Common questions and gotchas related to this structure
 */
```
Followed by the implementation, then a `// --- DEMO ---` section in `main()` that prints labeled output showing each operation in action.

---