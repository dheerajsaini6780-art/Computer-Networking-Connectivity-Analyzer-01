# Computer Network Connectivity Analyzer

## Introduction

The Computer Network Connectivity Analyzer is a console program written in C.
It represents computers and their direct network links as an undirected graph.
The user can create a network, add links, inspect its adjacency matrix, run
search algorithms, and identify groups that cannot communicate with one another.

## Problem statement

In a computer network, a direct link between two computers may allow them to
communicate, while other computers may only communicate through intermediate
computers. The project provides a simple way to represent these links and
determine which computers are reachable from one another.

## Objectives

- Represent computers and bidirectional links using a graph.
- Store the graph in an adjacency matrix.
- Demonstrate BFS with a queue and DFS with recursion.
- Check whether a path exists between selected computers.
- Find and display every connected group.
- Handle invalid menu choices, IDs, duplicate links, and self connections.

## Hardware and software requirements

**Hardware:** Any ordinary computer capable of running a C compiler. The
program uses a small amount of memory for networks of up to 1000 computers.

**Software:** A C11 compiler such as GCC (MinGW GCC on Windows), a terminal, and
an operating system supported by that compiler. No external libraries,
database, or network connection is required.

## Data structures and algorithms

- **Graph:** The network is an undirected graph. Computer IDs are integers from
  `0` through `n - 1`.
- **Adjacency matrix:** A two-dimensional `n` by `n` table stored as a flat C
  array. A cell is `1` when its row and column computers have a direct link;
  otherwise it is `0`. Both symmetric cells are set for each connection.
- **Queue:** BFS uses an array as a first-in, first-out queue.
- **Visited arrays:** BFS, DFS, path checking, and component searching mark
  computers already examined to avoid revisiting them.
- **Recursion:** DFS recursively explores one neighbor before returning to the
  previous computer.

## Architecture and working

`main.c` displays the menu, reads and validates user input, and prints results.
Graph creation and connection management are in `src/graph.c`. BFS, DFS, and
connectivity operations each have their own source file. Their declarations are
in `include/`.

The program starts without a network. The user initializes one by selecting a
computer count. Each computer gets an ID from zero upward. The user can then
add links or select an analysis from the menu. Initializing again replaces the
current network with a new empty one. The program runs entirely in memory and
frees its graph when the user exits.

## Algorithm explanations

### BFS

1. Mark the starting computer visited and enqueue it.
2. Dequeue the next computer and display its ID.
3. Scan its adjacency-matrix row; enqueue each directly connected computer not
   already visited.
4. Repeat until the queue is empty.

BFS visits reachable computers in increasing distance from the start. With an
adjacency matrix it takes O(V²) time and O(V) extra memory.

### DFS

1. Mark and display the starting computer.
2. Scan its adjacency-matrix row.
3. Recursively visit each directly connected computer that has not been visited.

With an adjacency matrix DFS takes O(V²) time. Its visited array and recursion
stack use O(V) extra memory.

### Path check

Run a BFS from the source computer. If the destination is encountered, a path
exists. If the queue empties first, there is no path between them.

### Connected components

Scan computer IDs in order. Whenever an unvisited computer is found, run BFS
from it and display every computer reached as a group. Continue until every
computer has been visited. An isolated computer is displayed as a group of one.

## Sample configuration and expected results

Initialize 6 computers, then add links `0-1`, `1-2`, and `3-4`. Computer `5`
has no links. The adjacency matrix is:

```text
      0  1  2  3  4  5
  0   0  1  0  0  0  0
  1   1  0  1  0  0  0
  2   0  1  0  0  0  0
  3   0  0  0  0  1  0
  4   0  0  0  1  0  0
  5   0  0  0  0  0  0
```

Expected output for searches from computer `0`:

```text
BFS order: 0 -> 1 -> 2
Visited 3 of 6 computers.

DFS order: 0 -> 1 -> 2
Visited 3 of 6 computers.

A communication path exists from computer 0 to computer 2.
No communication path exists from computer 0 to computer 4.

Group 1: 0, 1, 2
Group 2: 3, 4
Group 3: 5
Total connected groups: 3
```

The automated checks also cover a fully connected graph, a partially connected
graph, isolated computers, invalid IDs, and duplicate connections.

## Advantages

- The menu is small and straightforward to use.
- The matrix makes direct connections easy to display and understand.
- The project demonstrates common graph algorithms using standard C only.
- Duplicate links are not added twice, and invalid IDs receive an error message.

## Limitations

- The adjacency matrix uses O(V²) memory, so it is intended for small networks.
- Connections are unweighted and bidirectional.
- The network is not saved after the program exits.
- The program analyzes a model entered by the user; it does not inspect a real
  network or use networking protocols.

## Future scope

Possible extensions include saving and loading networks, allowing named
computers, adding weighted links, or finding the shortest route. These are not
needed for the current project requirements.

## Conclusion

The project models a computer network as a graph and uses an adjacency matrix
to store its links. BFS, recursive DFS, path checking, and connected-component
searches provide a clear demonstration of fundamental graph concepts in C.
