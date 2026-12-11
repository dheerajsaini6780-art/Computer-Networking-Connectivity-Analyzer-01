CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Iinclude
SOURCES = main.c src/graph.c src/bfs.c src/dfs.c src/connectivity.c
GRAPH_SOURCES = src/graph.c src/bfs.c src/dfs.c src/connectivity.c
TESTS = tests/test_graph.exe tests/test_bfs.exe tests/test_dfs.exe tests/test_connectivity.exe

.PHONY: all test clean
all: analyzer.exe
analyzer.exe: $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $@

tests/test_graph.exe: tests/test_graph.c src/graph.c
	$(CC) $(CFLAGS) $^ -o $@
tests/test_bfs.exe: tests/test_bfs.c src/graph.c src/bfs.c
	$(CC) $(CFLAGS) $^ -o $@
tests/test_dfs.exe: tests/test_dfs.c src/graph.c src/dfs.c
	$(CC) $(CFLAGS) $^ -o $@
tests/test_connectivity.exe: tests/test_connectivity.c $(GRAPH_SOURCES)
	$(CC) $(CFLAGS) $^ -o $@

test: $(TESTS)
	./tests/test_graph.exe
	./tests/test_bfs.exe
	./tests/test_dfs.exe
	./tests/test_connectivity.exe

clean:
	rm -f analyzer.exe $(TESTS)
