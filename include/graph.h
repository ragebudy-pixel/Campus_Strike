#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

/*
 * Graph (CSR adjacency).
 *
 * Undirected input edges are stored both ways (u->v and v->u), so m is the
 * number of directed adjacency entries (2 * undirected_edge_count).
 *
 * Complexity (graph_build_from_edges / CSR build):
 *   Time:  O(V + E)  where E is the number of directed entries stored.
 *   Space: O(V + E)  for offsets/targets/weights.
 */
typedef struct graph {
    int n;          /* number of nodes */
    int m;          /* number of directed edges (adjacency entries) */
    int *offsets;   /* length n + 1 */
    int *targets;   /* length m */
    double *weights;/* length m */
} graph;

typedef struct graph_edge {
    int u;
    int v;
    double w;
} graph_edge;

/* Initializes an empty graph (n=0,m=0, NULL arrays). */
void graph_init(graph *g);

/* Frees owned arrays and resets graph to empty. Safe on NULL/empty graph. */
void graph_free(graph *g);

/*
 * Builds a CSR graph from an undirected edge list.
 * Each input edge (u,v,w) is stored as both u->v and v->u.
 * Returns 0 on success, non-zero on invalid input/allocation failure.
 */
int graph_build_undirected(graph *g, int node_count, const graph_edge *edges, int edge_count);

/* Returns number of outgoing edges for node u, or 0 if out of range. */
int graph_degree(const graph *g, int u);

#endif /* GRAPH_H */
