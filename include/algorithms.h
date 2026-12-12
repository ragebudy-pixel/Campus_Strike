#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <stdbool.h>
#include <stddef.h>

#include "graph.h"

/* Shared algorithm counters (used for HUD/report/debug). Initialise with {0};
 * every algorithm that takes an algo_stats* resets it on entry. */
typedef struct algo_stats {
    long long heap_pushes;
    long long heap_pops;
    long long relaxations;   /* Dijkstra: dist improvements; Prim: key decreases */
    long long comparisons;   /* sorts: comparator calls */
    long long dsu_finds;     /* Kruskal */
    long long dsu_unions;    /* Kruskal: successful unions (= MST edges) */
    long long moves;         /* sorts: element copies (one element written once;
                                a swap counts as 3, merge sort counts the copy
                                into the buffer and the copy back) */
} algo_stats;

/*
 * Comparator for the generic sorts (merge_sort, quick_sort).
 * Returns <0 if a goes before b, 0 if equivalent, >0 if a goes after b.
 * ctx is passed through unchanged (may be NULL).
 */
typedef int (*algo_cmp_fn)(const void *a, const void *b, void *ctx);

/*
 * Dijkstra shortest paths (non-negative edge weights).
 *
 * Input:
 *   g    - CSR graph (n nodes, m directed adjacency entries)
 *   src  - source node index [0, n)
 *   dist - output array length n
 *   prev - output array length n
 *   st   - optional stats counters (may be NULL)
 *
 * Output:
 *   dist[v] = shortest distance from src to v, or INFINITY if unreachable
 *   prev[v] = previous node on a shortest path tree, or -1 if none/src
 *
 * Returns 0 on success, non-zero on invalid arguments.
 *
 * Complexity:
 *   Time:  O((V + E) log V) with a binary min-heap and decrease-key
 *   Space: O(V + E) total including the graph; O(V) auxiliary for heap/dist/prev
 */
int dijkstra(const graph *g, int src, double *dist, int *prev, algo_stats *st);

/*
 * Reconstructs path from src to dst using prev[] from Dijkstra.
 * Writes node indices into out (including src and dst).
 * Returns number of nodes in path, or -1 if dst unreachable / invalid / cap too small.
 */
int path_reconstruct(const int *prev, int src, int dst, int *out, int cap);

#endif /* ALGORITHMS_H */
