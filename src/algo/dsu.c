#include "algo/dsu.h"

#include <stdlib.h>

int dsu_init(dsu *d, int n) {
    if (!d) return -1;
    d->parent = NULL;
    d->rank = NULL;
    d->n = 0;
    d->components = 0;
    if (n < 0) return -2;
    if (n == 0) return 0;

    d->parent = (int *)malloc((size_t)n * sizeof(int));
    d->rank = (int *)calloc((size_t)n, sizeof(int));
    if (!d->parent || !d->rank) {
        dsu_free(d);
        return -3;
    }
    for (int i = 0; i < n; i++) d->parent[i] = i;
    d->n = n;
    d->components = n;
    return 0;
}

void dsu_free(dsu *d) {
    if (!d) return;
    free(d->parent);
    free(d->rank);
    d->parent = NULL;
    d->rank = NULL;
    d->n = 0;
    d->components = 0;
}

int dsu_find(dsu *d, int x) {
    if (!d || x < 0 || x >= d->n) return -1;
    /* Pass 1: locate the root. */
    int root = x;
    while (d->parent[root] != root) root = d->parent[root];
    /* Pass 2: path compression (iterative, no recursion depth issues). */
    while (d->parent[x] != root) {
        int next = d->parent[x];
        d->parent[x] = root;
        x = next;
    }
    return root;
}

bool dsu_unite(dsu *d, int a, int b) {
    int ra = dsu_find(d, a);
    int rb = dsu_find(d, b);
    if (ra < 0 || rb < 0 || ra == rb) return false;
    /* Union by rank: shallower tree goes under the deeper one. */
    if (d->rank[ra] < d->rank[rb]) {
        int t = ra;
        ra = rb;
        rb = t;
    }
    d->parent[rb] = ra;
    if (d->rank[ra] == d->rank[rb]) d->rank[ra]++;
    d->components--;
    return true;
}
