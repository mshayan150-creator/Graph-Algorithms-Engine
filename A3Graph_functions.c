/*
 * Name: Muhammad Shayan
 * Student ID: [Redacted]
 * Date: November 27, 2026
 * Assignment: CIS*2520 F26 Assignment 3 - Graphs, A3Graph
 *
 * A3Graph_functions.c: graph construction, traversal and path functions.
 */

#include "A3Graph.h"

/*
 * Converts an uppercase vertex letter to its zero-based index.
 * The graph labels are consecutive, starting with A at index zero.
 * This mapping is used throughout the graph algorithms.
 */
int vertex_index(char name) {
    return name - 'A';
}

/*
 * Converts a zero-based vertex index to its uppercase letter.
 * The first vertex is A, the second is B, and so on.
 * This is the inverse mapping of vertex_index().
 */
char vertex_name(int index) {
    return (char)('A' + index);
}

/*
 * Allocates and initializes a graph with n vertices.
 * Every adjacency-list pointer is set to NULL initially.
 * Returns NULL if allocating the graph structure fails.
 */
Graph *create_graph(int n) {
    Graph *g = malloc(sizeof(*g));
    int i;

    if (g == NULL) {
        return NULL;
    }
    g->n = n;
    for (i = 0; i < MAX_VERTICES; i++) {
        g->adj[i] = NULL;
    }
    return g;
}

/*
 * Allocates an edge and inserts it into the source vertex's list.
 * The insertion point preserves alphabetical neighbour order.
 * Returns false if the edge node cannot be allocated.
 */
bool add_edge(Graph *g, int from, int to, int weight) {
    Edge **link = &g->adj[from];
    Edge *edge;

    while (*link != NULL && (*link)->to < to) {
        link = &(*link)->next;
    }
    edge = malloc(sizeof(*edge));
    if (edge == NULL) {
        return false;
    }
    edge->to = to;
    edge->weight = weight;
    edge->next = *link;
    *link = edge;
    return true;
}

/*
 * Reads the vertex count and each directed weighted edge from the file.
 * Each edge is added through add_edge(), keeping lists sorted.
 * On allocation failure, frees the partial graph and returns NULL.
 */
Graph *read_graph(FILE *fp) {
    char line[MAX_LINE + 2];
    int n;
    Graph *g;

    if (fgets(line, sizeof(line), fp) == NULL || sscanf(line, "%d", &n) != 1) {
        return NULL;
    }
    g = create_graph(n);
    if (g == NULL) {
        return NULL;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        char from;
        char to;
        int weight;

        if (sscanf(line, " %c %c %d", &from, &to, &weight) == 3 &&
            !add_edge(g, vertex_index(from), vertex_index(to), weight)) {
            free_graph(g);
            return NULL;
        }
    }
    return g;
}

/*
 * Parses one formatted job line and maps its vertex letters to indexes.
 * Stores the job's vertex arguments through first and second as needed.
 * Returns the matching JOB_* constant for main() to execute.
 */
int parse_job(const char *line, int *first, int *second) {
    char command[5];
    char x;
    char y;

    if (sscanf(line, "%4s", command) != 1) {
        return 0;
    }
    if (strcmp(command, "LIST") == 0) {
        return JOB_LIST;
    }
    if (strcmp(command, "BFS") == 0 && sscanf(line, "%*s %c", &x) == 1) {
        *first = vertex_index(x);
        return JOB_BFS;
    }
    if (strcmp(command, "DFS") == 0 && sscanf(line, "%*s %c", &x) == 1) {
        *first = vertex_index(x);
        return JOB_DFS;
    }
    if (strcmp(command, "PATH") == 0 && sscanf(line, "%*s %c %c", &x, &y) == 2) {
        *first = vertex_index(x);
        *second = vertex_index(y);
        return JOB_PATH;
    }
    return 0;
}

/*
 * Prints one adjacency-list line for every vertex in the graph.
 * Neighbours already appear alphabetically in their linked lists.
 * Vertices with no outgoing edges are printed with only a colon.
 */
void print_list(const Graph *g) {
    int v;

    for (v = 0; v < g->n; v++) {
        const Edge *edge;

        printf("%c:", vertex_name(v));
        for (edge = g->adj[v]; edge != NULL; edge = edge->next) {
            printf(" %c(%d)", vertex_name(edge->to), edge->weight);
        }
        putchar('\n');
    }
}

/*
 * Runs BFS using a fixed-size queue and ignores edge weights.
 * Marks each vertex when enqueued, so it enters the queue only once.
 * Sorted lists give alphabetical visits; time is O(V + E).
 */
int bfs(const Graph *g, int start, int order[], int distance[]) {
    int queue[MAX_VERTICES];
    int head = 0;
    int tail = 0;
    int count = 0;
    int v;

    for (v = 0; v < g->n; v++) {
        distance[v] = INFINITE_DISTANCE;
    }
    distance[start] = 0;
    queue[tail++] = start;
    while (head < tail) {
        const Edge *edge;

        v = queue[head++];
        order[count++] = v;
        for (edge = g->adj[v]; edge != NULL; edge = edge->next) {
            if (distance[edge->to] == INFINITE_DISTANCE) {
                distance[edge->to] = distance[v] + 1;
                queue[tail++] = edge->to;
            }
        }
    }
    return count;
}

/*
 * Initializes the DFS visited array and starts the recursive traversal.
 * The order array receives only vertices reachable from start.
 * Returns the number of vertices visited by dfs_visit().
 */
int dfs(const Graph *g, int start, int order[]) {
    bool visited[MAX_VERTICES] = {false};
    int count = 0;

    dfs_visit(g, start, visited, order, &count);
    return count;
}

/*
 * Marks the current vertex before recursion, preventing cycles.
 * Recursively visits sorted, unvisited neighbours in alphabetical order.
 * Each vertex and edge is processed once; time is O(V + E).
 */
void dfs_visit(const Graph *g, int v, bool visited[], int order[], int *count) {
    const Edge *edge;

    visited[v] = true;
    order[(*count)++] = v;
    for (edge = g->adj[v]; edge != NULL; edge = edge->next) {
        if (!visited[edge->to]) {
            dfs_visit(g, edge->to, visited, order, count);
        }
    }
}

/*
 * Computes shortest distances and predecessors from the start vertex.
 * Each iteration selects the nearest unvisited vertex; index order breaks ties.
 * Strict relaxation preserves the first predecessor for equal paths.
 * With adjacency lists and a linear selection scan, time is O(V^2 + E).
 */
void dijkstra(const Graph *g, int start, int distance[], int predecessor[]) {
    bool visited[MAX_VERTICES] = {false};
    int i;

    for (i = 0; i < g->n; i++) {
        distance[i] = INFINITE_DISTANCE;
        predecessor[i] = NO_VERTEX;
    }
    distance[start] = 0;

    for (i = 0; i < g->n; i++) {
        int v = NO_VERTEX;
        int candidate;
        const Edge *edge;

        /* The ascending scan gives alphabetical tie-breaking. */
        for (candidate = 0; candidate < g->n; candidate++) {
            if (!visited[candidate] && distance[candidate] != INFINITE_DISTANCE &&
                (v == NO_VERTEX || distance[candidate] < distance[v])) {
                v = candidate;
            }
        }
        if (v == NO_VERTEX) {
            break;
        }
        visited[v] = true;
        for (edge = g->adj[v]; edge != NULL; edge = edge->next) {
            int new_distance = distance[v] + edge->weight;

            if (distance[edge->to] == INFINITE_DISTANCE ||
                new_distance < distance[edge->to]) {
                distance[edge->to] = new_distance;
                predecessor[edge->to] = v;
            }
        }
    }
}

/*
 * Follows predecessor links backward from end until start is reached.
 * Reverses the collected indexes so path is ordered from start to end.
 * Returns zero when the predecessor chain does not reach start.
 */
int build_path(const int predecessor[], int start, int end, int path[]) {
    int backwards[MAX_VERTICES];
    int count = 0;
    int v = end;
    int i;

    while (v != NO_VERTEX && count < MAX_VERTICES) {
        backwards[count++] = v;
        if (v == start) {
            for (i = 0; i < count; i++) {
                path[i] = backwards[count - i - 1];
            }
            return count;
        }
        v = predecessor[v];
    }
    return 0;
}

/*
 * Frees every edge node in each adjacency list, then frees the graph.
 * A NULL graph pointer is accepted and has no effect.
 * This releases all memory allocated while reading the graph.
 */
void free_graph(Graph *g) {
    int v;

    if (g == NULL) {
        return;
    }
    for (v = 0; v < g->n; v++) {
        Edge *edge = g->adj[v];

        while (edge != NULL) {
            Edge *next = edge->next;
            free(edge);
            edge = next;
        }
    }
    free(g);
}
