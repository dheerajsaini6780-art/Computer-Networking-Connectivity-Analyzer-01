# Computer Network Connectivity Analyzer

A beginner friendly, menu driven C program for studying whether computers in a
network can communicate. The program stores bidirectional connections in an
adjacency matrix and uses BFS and DFS to explore the network.

## Features

- Initialize or reset a network with 1 to 1000 computers (IDs start at 0).
- Add bidirectional connections and reject duplicate or self connections.
- Display the adjacency matrix.
- Run BFS or DFS from a computer chosen by the user.
- Check whether a path exists between two chosen computers.
- List every connected component.
- Validate menu choices and computer IDs.

## Compile and run

From the project folder, compile all source files:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude main.c src/graph.c src/bfs.c src/dfs.c src/connectivity.c -o analyzer.exe
```

Then start the program:

```powershell
.\analyzer.exe
```

Alternatively, use `make` to build and `make test` to compile and run the small
algorithm checks. In VS Code, open this folder and run `main.c` in the terminal
with the Code Runner extension; the workspace setting compiles all project
source files and leaves the terminal interactive for menu input.

## Menu

```text
1. Initialize or reset network
2. Add connection
3. Display adjacency matrix
4. Perform BFS traversal
5. Perform DFS traversal
6. Check path between two computers
7. Find connected components
8. Exit
```

Initialize the network first. Connections and searches use computer IDs from
`0` to `computer_count - 1`. BFS and DFS begin at the ID you enter.

See [docs/project_report.md](docs/project_report.md) for the project report and
[docs/algorithm.txt](docs/algorithm.txt) for short algorithm notes. Follow
[docs/sample_run.md](docs/sample_run.md) to practice a complete menu session.
