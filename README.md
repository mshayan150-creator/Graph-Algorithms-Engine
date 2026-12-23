# Graph Algorithms Engine

A command-line graph processing application written in C99. Developed for CIS*2520 (Data Structures) at the University of Guelph, the project implements directed weighted graphs, graph traversal, and shortest-path computation.

## Features

- Dynamically allocated linked-list edges with alphabetically sorted adjacency lists.
- Breadth-first search (BFS) using an array-backed queue, reporting unweighted distances.
- Recursive depth-first search (DFS) with cycle prevention through visited-state tracking.
- Dijkstra's shortest-path algorithm with deterministic alphabetical tie-breaking and predecessor-based path reconstruction.
- File-driven batch processing: load a graph once and execute multiple independent queries.
- Handling of unreachable destinations, source-to-source paths, file-opening errors, and graph allocation failures.
- Cleanup of dynamically allocated graph memory.

## Build

Requires Clang and Make. Run in a compatible terminal (Linux, macOS, or WSL):

```sh
git clone https://github.com/mshayan150-creator/Graph-Algorithms-Engine.git
cd Graph-Algorithms-Engine
make
```

Use `make clean` to remove build artifacts.

## Usage

Create `graph.txt`:

```text
4
A B 4
A C 1
C B 2
B D 3
C D 8
```

Create `jobs.txt`:

```text
LIST
BFS A
DFS A
PATH A D
PATH D A
```

Run:

```sh
./A3Graph graph.txt jobs.txt
```

Expected output:

```text
LIST
A: B(4) C(1)
B: D(3)
C: B(2) D(8)
D:
BFS A: A(0) B(1) C(1) D(2)
DFS A: A B D C
PATH A D: A C B D length 6
PATH D A: no path
```

The graph file begins with the vertex count, followed by directed edges in `source destination weight` format. The current implementation supports 1–26 vertices labeled A–Z and integer edge weights from 1–99. Input files are assumed to follow the specified format.

## Algorithm complexity

| Operation | Time complexity |
| --- | --- |
| Sorted edge insertion | O(out-degree) |
| Adjacency-list display | O(V + E) |
| BFS | O(V + E) |
| DFS | O(V + E) |
| Dijkstra (linear vertex selection) | O(V² + E) |
| Path reconstruction | O(V) |

V denotes vertices and E denotes directed edges. Graph storage scales as O(V + E) in the adjacency-list model; the implementation uses a fixed 26-entry vertex array and dynamically allocated edges.

## Project structure

| File | Responsibility |
| --- | --- |
| `A3Graph.c` | Command-line interface and job execution |
| `A3Graph.h` | Course-provided structures, constants, and interfaces |
| `A3Graph_functions.c` | Graph construction, traversal, shortest paths, and memory cleanup |
| `Makefile` | C99 build configuration |

## Future improvements

- Dynamic vertex storage and support for larger graphs.
- Min-heap-based Dijkstra for improved scalability on sparse graphs.
- Robust input validation for malformed files and out-of-range vertices or weights.
- Automated correctness tests, memory-safety checks, and continuous integration.

## Author

Muhammad Shayan — Computer Science, University of Guelph.

Originally developed as an academic project in Fall 2026 using course-provided interfaces and starter materials.
