# Computer Network Connectivity Analyzer

A small C11 command-line project for exploring an undirected network graph.
It runs BFS and DFS from node 0, reports connected components, and summarizes
node and link statistics.

## Build and run

```sh
make
./analyzer [path/to/network.txt]
```

The default input is `data/network.txt`. Its first line is `node_count edge_count`;
the remaining lines are zero-based endpoint pairs. Reports are written to
`output/`. Run the executable from the project root so these paths resolve.

## Project layout

- `include/`, `src/`: graph model and algorithms
- `data/`: example networks (`network.txt` and disconnected `backup.txt`)
- `output/`: generated traversal and analysis reports
- `tests/`: small assertion-based test programs
- `docs/algorithm.txt`: format and algorithm notes

The `docs/screenshots/` directory is reserved for screenshots. A PDF report
and flowchart image can be added there when their content is available.
