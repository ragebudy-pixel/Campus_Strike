#include "algo/prim.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "algo/heap.h"

int prim_mst(const graph *g, int root, int *parent, long *total, algo_stats *st) {
    if (st) memset(st, 0, sizeof(*st));
    if (total) *total = 0;
    if (!g || !parent || g->n < 0) return -1;
    if (g->n == 0) return 0;
    if (!g->offsets || (g->m > 0 && (!g->targets || !g->weights))) return -1;
    if (root < 0 || root >= g->n) return -1;

    const int n = g->n;
    double *key = (double *)malloc((size_t)n * sizeof(double));
    unsigned char *in_tree = (unsigned char *)calloc((size_t)n, 1);
    min_heap h;
    if (!key || !in_tree || heap_init(&h, n) != 0) {
        free(key);
        free(in_tree);
        return -2;
    }
    for (int i = 0; i < n; i++) {
        key[i] = INFINITY;
        parent[i] = -1;
    }

    double sum = 0.0;
    int tree_edges = 0;

    /* Start at root; afterwards restart at any unreached vertex (forest). */
    for (int k = -1; k < n; k++) {
        int s = (k < 0) ? root : k;
        if (in_tree[s] || h.pos[s] != -1) continue;
        key[s] = 0.0;
        parent[s] = -1;
        heap_push(&h, s, key);
        if (st) st->heap_pushes++;

        while (!heap_empty(&h)) {
            int u = heap_pop_min(&h, key);
            if (u < 0) break;
            if (st) st->heap_pops++;
            in_tree[u] = 1;
            if (parent[u] >= 0) {
                sum += key[u];
                tree_edges++;
            }

            for (int ei = g->offsets[u]; ei < g->offsets[u + 1]; ei++) {
                int v = g->targets[ei];
                double w = g->weights[ei];
                if (v < 0 || v >= n || in_tree[v] || isnan(w)) continue;
                if (w < key[v]) {
                    key[v] = w;
                    parent[v] = u;
                    if (st) st->relaxations++;
                    if (h.pos[v] == -1) {
                        heap_push(&h, v, key);
                        if (st) st->heap_pushes++;
                    } else {
                        heap_decrease_key(&h, v, key);
                    }
                }
            }
        }
    }

    heap_free(&h);
    free(key);
    free(in_tree);
    if (total) *total = (long)floor(sum + 0.5);
    return tree_edges;
}
