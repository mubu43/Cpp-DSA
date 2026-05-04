# Data Structures & Algorithms in C++

A learning-focused, single-repository collection of standalone C++
implementations of common data structures and algorithms. Every file is
self-contained: it compiles independently and runs a `main()` demo at the
bottom that exercises every operation with printed output.

## Style rules followed by every file

- C++11 only — no templates, no STL containers, no smart pointers, no
  member initializer lists, no `auto`, no operator overloading, no move
  semantics.
- Constructors initialize members in the body using `=` assignments.
- All storage is plain arrays / raw pointers with explicit `new` / `delete`.
- Every function has a comment block describing what it does, parameters,
  return value, and time complexity.
- Every non-trivial line of logic has an inline comment explaining the
  reasoning.
- Variable names are spelled out (`currentNode`, `parentIndex`).

Each file starts with a header block of the form:

```
/*
 * [Name]
 *
 * Description:      ...
 * Use cases:        ...
 * Time complexity:  ...
 * Space complexity: ...
 *
 * Interview notes:  ...
 */
```

followed by the implementation and a `// --- DEMO ---` section.

## Layout

```
data_structures/
  dynamic_array.cpp
  stack.cpp
  queue.cpp
  linked_list.cpp
  doubly_linked_list.cpp
  bst.cpp
  min_heap.cpp
  max_heap.cpp
  priority_queue.cpp
  hash_map.cpp
  graph_directed.cpp
  graph_undirected.cpp

algorithms/
  sorting/
    bubble_sort.cpp
    selection_sort.cpp
    insertion_sort.cpp
    merge_sort.cpp
    quick_sort.cpp
    heap_sort.cpp
  searching/
    linear_search.cpp
    binary_search_iterative.cpp
    binary_search_recursive.cpp
  graph/
    bfs.cpp
    dfs.cpp
    dijkstra.cpp
    cycle_detection_directed.cpp
    cycle_detection_undirected.cpp
    topological_sort.cpp
  tree/
    level_order_traversal.cpp
    tree_height.cpp
    lowest_common_ancestor.cpp
    is_balanced.cpp
    diameter.cpp
  array_string/
    two_pointer.cpp
    sliding_window.cpp
    kadane.cpp
    binary_search_on_answer.cpp
    dutch_national_flag.cpp
  recursion_backtracking/
    fibonacci.cpp
    n_queens.cpp
    subsets.cpp
    permutations.cpp
```

## Building and running

Each file is independent. To build and run any one of them:

```bash
g++ -std=c++11 -Wall -Wextra path/to/file.cpp -o /tmp/demo && /tmp/demo
```

To build and run **every** demo at once:

```bash
./build_all.sh
```
