CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Iinclude
SOURCES = main.c src/graph.c src/bfs.c src/dfs.c src/connectivity.c src/network_stats.c src/file_handler.c

.PHONY: all clean
all: analyzer
analyzer: $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $@
clean:
	rm -f analyzer
