# Sample Menu Run

This example initializes four computers, adds links `0-1` and `1-2`, and leaves
computer `3` isolated. Type each value at the matching prompt and press Enter.

## 1. Start the program

```text
========== COMPUTER NETWORK CONNECTIVITY ANALYZER ==========
1. Initialize or reset network
2. Add connection
3. Display adjacency matrix
4. Perform BFS traversal
5. Perform DFS traversal
6. Check path between two computers
7. Find connected components
8. Exit
Enter your choice: 2
Initialize a network first (menu option 1).
```

The network must be initialized before adding connections. Select option `1` and
enter the number of computers:

```text
Enter your choice: 1
Number of computers (1-1000): 4
Network initialized with 4 computers (IDs 0 to 3).
```

## 2. Add connections

Select option `2` for each connection. Enter the two computer IDs when prompted:

```text
Enter your choice: 2
First computer ID: 0
Second computer ID: 1
Connection added between computer 0 and computer 1.

Enter your choice: 2
First computer ID: 1
Second computer ID: 2
Connection added between computer 1 and computer 2.
```

## 3. Display the matrix

Select option `3`. A `1` marks a direct connection; a `0` means no direct link.

```text
Adjacency Matrix (1 = connected, 0 = not directly connected)
      0  1  2  3
  0   0  1  0  0
  1   1  0  1  0
  2   0  1  0  0
  3   0  0  0  0
```

## 4. Run BFS and DFS

Choose option `4` and start at computer `0`:

```text
Enter your choice: 4
Starting computer ID: 0
BFS order: 0 -> 1 -> 2
Visited 3 of 4 computers.
```

Choose option `5` and enter `0` again. For this chain, DFS has the same order:

```text
Enter your choice: 5
Starting computer ID: 0
DFS order: 0 -> 1 -> 2
Visited 3 of 4 computers.
```

## 5. Check paths and groups

Choose option `6`, then enter source `0` and destination `2`. The program reports
that a path exists. Try destination `3`; it reports no path because computer 3
is isolated.

Choose option `7` to list the groups:

```text
Group 1: 0, 1, 2
Group 2: 3
Total connected groups: 2
Network status: disconnected.
```

This does not conflict with the path from `0` to `2`: those two computers are in
the same group, while computer `3` is in a separate group.

Choose option `8` to exit the program.
