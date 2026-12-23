/*
 * Name: Muhammad Shayan
 * Student ID: [Redacted]
 * Date: November 27, 2026
 * Assignment: CIS*2520 F26 Assignment 3 - Graphs, A3Graph
 *
 * A3Graph.c: main() of the program A3Graph.
 */

#include "A3Graph.h"

/*
 * Opens the graph and job files specified on the command line.
 * Loads the graph once, then runs each parsed job on that graph.
 * Prints each result in the format required by the assignment.
 */
int main(int argc, char *argv[]) {
    FILE *graph_file;
    FILE *jobs_file;
    Graph *graph;
    char line[MAX_LINE + 2];

    if (argc < 2 || (graph_file = fopen(argv[1], "r")) == NULL) {
        fprintf(stderr, MSG_NO_GRAPH);
        return 1;
    }
    if (argc < 3 || (jobs_file = fopen(argv[2], "r")) == NULL) {
        fprintf(stderr, MSG_NO_JOBS);
        fclose(graph_file);
        return 1;
    }

    graph = read_graph(graph_file);
    fclose(graph_file);
    if (graph == NULL) {
        fclose(jobs_file);
        return 1;
    }

    while (fgets(line, sizeof(line), jobs_file) != NULL) {
        int first = NO_VERTEX;
        int second = NO_VERTEX;
        int job = parse_job(line, &first, &second);

        if (job == JOB_LIST) {
            puts("LIST");
            print_list(graph);
        } else if (job == JOB_BFS) {
            int order[MAX_VERTICES];
            int distance[MAX_VERTICES];
            int count = bfs(graph, first, order, distance);
            int i;

            printf("BFS %c:", vertex_name(first));
            for (i = 0; i < count; i++) {
                printf(" %c(%d)", vertex_name(order[i]), distance[order[i]]);
            }
            putchar('\n');
        } else if (job == JOB_DFS) {
            int order[MAX_VERTICES];
            int count = dfs(graph, first, order);
            int i;

            printf("DFS %c:", vertex_name(first));
            for (i = 0; i < count; i++) {
                printf(" %c", vertex_name(order[i]));
            }
            putchar('\n');
        } else if (job == JOB_PATH) {
            int distance[MAX_VERTICES];
            int predecessor[MAX_VERTICES];
            int path[MAX_VERTICES];
            int count;
            int i;

            printf("PATH %c %c:", vertex_name(first), vertex_name(second));
            dijkstra(graph, first, distance, predecessor);
            count = build_path(predecessor, first, second, path);
            if (count == 0) {
                printf(" no path\n");
            } else {
                for (i = 0; i < count; i++) {
                    printf(" %c", vertex_name(path[i]));
                }
                printf(" length %d\n", distance[second]);
            }
        }
    }

    fclose(jobs_file);
    free_graph(graph);
    return 0;
}
