#ifndef ALGO_KRUSKAL_H
#define ALGO_KRUSKAL_H

#include "algorithms.h"

/* Undirected weighted edge (integer weight) used by Kruskal and the relay graph. */
typedef struct edge {
    int u;
    int v;
    long w;
} edge;

/*
 * kruskal_mst - minimum spanning tree / forest by Kruskal's algorithm.
 *
 * Purpose:
 *   Pick the cheapest set of edges that connects every vertex (Relay Network
 *   finale; cross-checked against Prim).
 *
 * Input:
 *   n      - number of vertices (0..n-1), n >= 0
 *   edges  - m undirected edges (u, v, w); not modified (we sort a copy)
 *   out    - output array with room for at least max(n - 1, 0) edges
 *   total  - receives the sum of the chosen weights (may be NULL)
 *   st     - optional counters: comparisons (merge sort), dsu_finds,
 *            dsu_unions; reset on entry (may be NULL)
 *
 * Output:
 *   Returns the number of MST edges written to out: n - 1 when the graph is
 *   connected, fewer when it is not (then out is a minimum spanning FOREST
 *   with n - returned_count components; callers report it). Returns -1 on
 *   invalid arguments, -2 on allocation failure, -3 if an edge endpoint is out
 *   of range. Edges are emitted in the order they were accepted (non-
 *   decreasing weight; equal weights keep input order because the sort is
 *   stable, so the result is deterministic).
 *
 * Data structures:
 *   A copy of the edge list sorted by weight with OUR merge_sort (stable),
 *   and a DSU (path compression + union by rank) to detect cycles.
 *
 * Complexity:
 *   Time:  O(E log E) for the sort + O(E alpha(V)) for the DSU = O(E log E)
 *          (= O(E log V) since E <= V^2).
 *   Space: O(E) for the sorted copy and merge buffer + O(V) for the DSU.
 *
 * Correctness invariant:
 *   Before each step, the accepted edge set F is contained in some minimum
 *   spanning forest. The next edge e = (u, v) of minimum remaining weight
 *   either closes a cycle (find(u) == find(v): skipping it is safe) or is a
 *   lightest edge crossing the cut (component of u | rest of the graph), so by
 *   the cut property F + e is still contained in a minimum spanning forest.
 */
int kruskal_mst(int n, const edge *edges, int m, edge *out, long *total, algo_stats *st);

#endif /* ALGO_KRUSKAL_H */
