/*
 * Name: Muhammad Shayan
 * Student ID: [Redacted]
 * Date: November 27, 2026
 * Assignment: CIS*2520 F26 Assignment 3 - Graphs, A3Graph
 *
 * A3Graph.h: constants, structures and function prototypes for A3Graph.
 *
 * This file is the instructor's. Fill in the name block above ONLY.
 * Do not change anything below it: do not add libraries, #defines,
 * prototypes or helper functions here. The grader compiles your code with
 * the instructor's copy of this file, so anything you add here is lost and
 * code that needs it will not compile. #include any other library in the
 * .c file that needs it, and put helper functions in A3Graph_functions.c.
 */

#ifndef A3GRAPH_H
#define A3GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_VERTICES 26        /* the vertices are A, B, ... : at most 26 */
#define MAX_WEIGHT 99          /* an edge weight is 1 to 99 */
#define MAX_LINE 80            /* a line of either file has at most 80 characters */
#define NO_VERTEX (-1)         /* predecessor of the start, or of a vertex not reached */
#define INFINITE_DISTANCE (-1) /* distance of a vertex not reached */

/* Jobs returned by parse_job() */
#define JOB_LIST 1
#define JOB_BFS 2
#define JOB_DFS 3
#define JOB_PATH 4

/* The error messages: fprintf(stderr, MSG_NO_GRAPH); */
#define MSG_NO_GRAPH "Error: cannot open the graph file.\n"
#define MSG_NO_JOBS "Error: cannot open the job file.\n"

/* One entry of a neighbour list: an edge from its list's vertex to "to" */
typedef struct Edge {
    int to;                    /* 0 = A, 1 = B, ... */
    int weight;                /* 1 to 99 */
    struct Edge *next;         /* the next neighbour, in alphabetical order */
} Edge;

/* A directed, weighted graph stored as adjacency lists */
typedef struct Graph {
    int n;                     /* number of vertices: 1 to 26 */
    Edge *adj[MAX_VERTICES];   /* adj[i] = neighbour list of vertex i */
} Graph;

/* Function prototypes (descriptions are in A3Graph_functions.c) */
int vertex_index(char name);
char vertex_name(int index);
Graph *create_graph(int n);
bool add_edge(Graph *g, int from, int to, int weight);
Graph *read_graph(FILE *fp);
int parse_job(const char *line, int *first, int *second);
void print_list(const Graph *g);
int bfs(const Graph *g, int start, int order[], int distance[]);
int dfs(const Graph *g, int start, int order[]);
void dfs_visit(const Graph *g, int v, bool visited[], int order[], int *count);
void dijkstra(const Graph *g, int start, int distance[], int predecessor[]);
int build_path(const int predecessor[], int start, int end, int path[]);
void free_graph(Graph *g);

#endif
