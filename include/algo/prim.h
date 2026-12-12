#ifndef ALGO_PRIM_H
#define ALGO_PRIM_H

#include "algorithms.h"
#include "graph.h"

/*
 * prim_mst - minimum spanning tree / forest by Prim's algorithm (binary heap).
 *
 * Purpose:
 *   Grow the cheapest relay tree outward from a root relay (Relay Network
 *   finale; cross-checked against Kruskal).
 *
 * Input:
 *   g      - undirected CSR graph (graph_build_undirected); weights must be
 *            non-negative whole numbers so the total fits a long exactly
 *   root   - vertex the tree is grown from, 0 <= root < g->n
 *   parent - output array of length g->n
 *   total  - receives the sum of tree edge weights (may be NULL)
 *   st     - optional counters: heap_pushes, heap_pops, relaxations (key
 *            decreases); reset on entry (may be NULL)
 *
 * Output:
 *   parent[v] = vertex that connects v to the tree, -1 for a tree root.
 *   If the graph is disconnected, Prim restarts from the lowest-numbered
 *   unreached vertex, producing a minimum spanning FOREST (each restart is
 *   another root with parent -1) - this keeps totals comparable with Kruskal.
 *   Returns the number of tree edges (g->n - components; g->n - 1 when
 *   connected), or a negative value on invalid input / allocation failure.
 *
 * Data structures:
 *   key[v]  - cheapest known edge weight connecting v to the tree
 *   in_tree - visited flags
 *   min_heap (algo/heap.h): indexed binary heap over key[] with decrease-key.
 *
 * Complexity:
 *   Time:  O(E log V): each vertex is pushed/popped once (O(V log V)) and each
 *          adjacency entry may cause one decrease-key (O(E log V)).
 *   Space: O(V) for key/in_tree/heap (plus the O(V + E) graph itself).
 *
 * Correctness invariant:
 *   The popped vertices form a tree T that is a subtree of some MST, and for
 *   every vertex v outside T, key[v] is the lightest edge from T to v. The
 *   popped vertex u has the minimum key, i.e. (parent[u], u) is a lightest
 *   edge crossing the cut (T | V - T); by the cut property T + u is still part
 *   of an MST.
 */
int prim_mst(const graph *g, int root, int *parent, long *total, algo_stats *st);

#endif /* ALGO_PRIM_H */
