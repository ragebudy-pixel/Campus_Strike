#ifndef ALGO_DSU_H
#define ALGO_DSU_H

#include <stdbool.h>

/*
 * dsu - Disjoint Set Union (union-find), used by Kruskal.
 *
 * Purpose:
 *   Maintain a partition of {0..n-1} into disjoint sets and answer "are u and
 *   v already connected?" while edges are added.
 *
 * Data structures:
 *   parent[x] - parent pointer in a forest; x is a root iff parent[x] == x
 *   rank[x]   - upper bound on the height of x's tree (only meaningful at roots)
 *   components - number of disjoint sets (starts at n, -1 per successful unite)
 *
 * Operations:
 *   dsu_find  - returns the root of x and compresses the path (every node on
 *               the path is re-pointed straight at the root).
 *   dsu_unite - union by rank: the root of smaller rank is attached under the
 *               other; equal ranks -> pick one and increase its rank.
 *
 * Complexity:
 *   init: O(n) time, O(n) space.
 *   find / unite: O(alpha(n)) amortised (inverse Ackermann, < 5 for any
 *   practical n) thanks to path compression + union by rank; O(log n) worst
 *   case for a single call.
 *
 * Invariant:
 *   Two elements are in the same set iff dsu_find returns the same root for
 *   both. Union by rank keeps every tree height <= log2(size of the set).
 */
typedef struct dsu {
    int *parent;
    int *rank;
    int n;
    int components;
} dsu;

/* Returns 0 on success, non-zero on invalid n / allocation failure. */
int dsu_init(dsu *d, int n);
void dsu_free(dsu *d);

/* Root of x (with path compression), or -1 if x is out of range. */
int dsu_find(dsu *d, int x);

/* Merges the sets of a and b. Returns true if they were different sets. */
bool dsu_unite(dsu *d, int a, int b);

#endif /* ALGO_DSU_H */
