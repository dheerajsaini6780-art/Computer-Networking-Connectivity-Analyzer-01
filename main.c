#include "bfs.h"
#include "connectivity.h"
#include "dfs.h"
#include "graph.h"
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPUTERS 1000

/* Read one whole number from a line. Returns 0 if the user closes the input. */
static int read_number(const char *prompt, long *number) {
    char line[128];

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }

        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int character;
            while ((character = getchar()) != '\n' && character != EOF) {
                /* Discard the rest of an overlong input line. */
            }
        }

        errno = 0;
        char *end = NULL;
        long value = strtol(line, &end, 10);
        while (end != NULL && isspace((unsigned char)*end)) {
            ++end;
        }

        if (errno == 0 && end != line && end != NULL && *end == '\0') {
            *number = value;
            return 1;
        }

        puts("Please enter a whole number.");
    }
}

static int read_computer_id(const Graph *graph, const char *prompt, size_t *id) {
    long value;
    for (;;) {
        if (!read_number(prompt, &value)) {
            return 0;
        }
        if (value >= 0 && (size_t)value < graph->computer_count) {
            *id = (size_t)value;
            return 1;
        }
        printf("Invalid computer ID. Enter a number from 0 to %zu.\n",
               graph->computer_count - 1);
    }
}

static void display_menu(void) {
    puts("\n========== COMPUTER NETWORK CONNECTIVITY ANALYZER ==========");
    puts("1. Initialize or reset network");
    puts("2. Add connection");
    puts("3. Display adjacency matrix");
    puts("4. Perform BFS traversal");
    puts("5. Perform DFS traversal");
    puts("6. Check path between two computers");
    puts("7. Find connected components");
    puts("8. Exit");
}

static int require_network(const Graph *graph) {
    if (graph == NULL) {
        puts("Initialize a network first (menu option 1).");
        return 0;
    }
    return 1;
}

static void initialize_network(Graph **graph) {
    long count;
    for (;;) {
        if (!read_number("Number of computers (1-1000): ", &count)) {
            return;
        }
        if (count >= 1 && count <= MAX_COMPUTERS) {
            break;
        }
        printf("Enter a number between 1 and %d.\n", MAX_COMPUTERS);
    }

    Graph *new_graph = graph_create((size_t)count);
    if (new_graph == NULL) {
        puts("Could not create the network. There may not be enough memory.");
        return;
    }

    graph_destroy(*graph);
    *graph = new_graph;
    printf("Network initialized with %zu computers (IDs 0 to %zu).\n",
           new_graph->computer_count, new_graph->computer_count - 1);
}

static void add_connection(Graph *graph) {
    if (!require_network(graph)) {
        return;
    }

    size_t first;
    size_t second;
    if (!read_computer_id(graph, "First computer ID: ", &first) ||
        !read_computer_id(graph, "Second computer ID: ", &second)) {
        return;
    }

    int result = graph_add_connection(graph, first, second);
    if (result == 0) {
        printf("Connection added between computer %zu and computer %zu.\n", first, second);
    } else if (result == 1) {
        puts("Those computers are already connected; no duplicate was added.");
    } else {
        puts("A computer cannot connect to itself.");
    }
}

static void display_matrix(const Graph *graph) {
    if (!require_network(graph)) {
        return;
    }

    printf("\nAdjacency Matrix (1 = connected, 0 = not directly connected)\n    ");
    for (size_t column = 0; column < graph->computer_count; ++column) {
        printf("%3zu", column);
    }
    putchar('\n');

    for (size_t row = 0; row < graph->computer_count; ++row) {
        printf("%3zu ", row);
        for (size_t column = 0; column < graph->computer_count; ++column) {
            printf("%3d", graph_has_connection(graph, row, column));
        }
        putchar('\n');
    }
}

static void display_traversal(const Graph *graph, int use_bfs) {
    if (!require_network(graph)) {
        return;
    }

    size_t start;
    if (!read_computer_id(graph, "Starting computer ID: ", &start)) {
        return;
    }

    size_t *order = malloc(graph->computer_count * sizeof(*order));
    if (order == NULL) {
        puts("Could not allocate memory for the traversal.");
        return;
    }

    size_t count;
    if (use_bfs) {
        count = bfs_traverse(graph, start, order, graph->computer_count);
    } else {
        count = dfs_traverse(graph, start, order, graph->computer_count);
    }

    if (count == 0) {
        puts("Traversal could not complete. Please try again.");
        free(order);
        return;
    }

    printf("%s order: ", use_bfs ? "BFS" : "DFS");
    for (size_t index = 0; index < count; ++index) {
        printf("%s%zu", index == 0 ? "" : " -> ", order[index]);
    }
    printf("\nVisited %zu of %zu computers.\n", count, graph->computer_count);
    free(order);
}

static void check_path(const Graph *graph) {
    if (!require_network(graph)) {
        return;
    }

    size_t source;
    size_t destination;
    if (!read_computer_id(graph, "Source computer ID: ", &source) ||
        !read_computer_id(graph, "Destination computer ID: ", &destination)) {
        return;
    }

    int result = graph_has_path(graph, source, destination);
    if (result == 1) {
        printf("A communication path exists from computer %zu to computer %zu.\n",
               source, destination);
    } else if (result == 0) {
        printf("No communication path exists from computer %zu to computer %zu.\n",
               source, destination);
    } else {
        puts("Could not check the path because memory allocation failed.");
    }
}

static void display_components(const Graph *graph) {
    if (!require_network(graph)) {
        return;
    }

    size_t *order = malloc(graph->computer_count * sizeof(*order));
    unsigned char *listed = calloc(graph->computer_count, sizeof(*listed));
    if (order == NULL || listed == NULL) {
        puts("Could not allocate memory to find the connected groups.");
        free(order);
        free(listed);
        return;
    }

    size_t component_number = 0;
    for (size_t start = 0; start < graph->computer_count; ++start) {
        if (listed[start]) {
            continue;
        }

        size_t count = bfs_traverse(graph, start, order, graph->computer_count);
        if (count == 0) {
            puts("Could not complete the component search.");
            free(order);
            free(listed);
            return;
        }

        ++component_number;
        printf("Group %zu: ", component_number);
        for (size_t index = 0; index < count; ++index) {
            printf("%s%zu", index == 0 ? "" : ", ", order[index]);
            listed[order[index]] = 1;
        }
        putchar('\n');
    }

    printf("Total connected groups: %zu\n", component_number);
    if (component_number == 1) {
        puts("Network status: connected.");
    } else {
        puts("Network status: disconnected.");
    }
    free(order);
    free(listed);
}

int main(void) {
    Graph *graph = NULL;
    long choice;

    for (;;) {
        display_menu();
        if (!read_number("Enter your choice: ", &choice)) {
            puts("\nInput closed. Exiting the analyzer.");
            break;
        }

        switch (choice) {
            case 1:
                initialize_network(&graph);
                break;
            case 2:
                add_connection(graph);
                break;
            case 3:
                display_matrix(graph);
                break;
            case 4:
                display_traversal(graph, 1);
                break;
            case 5:
                display_traversal(graph, 0);
                break;
            case 6:
                check_path(graph);
                break;
            case 7:
                display_components(graph);
                break;
            case 8:
                puts("Exiting the analyzer. Goodbye!");
                graph_destroy(graph);
                return 0;
            default:
                puts("Invalid menu choice. Enter a number from 1 to 8.");
        }
    }

    graph_destroy(graph);
    return 0;
}
