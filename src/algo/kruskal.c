#include "algo/kruskal.h"

#include <stdlib.h>
#include <string.h>

#include "algo/dsu.h"
#include "algo/merge_sort.h"

static int edge_weight_cmp(const void *a, const void *b, void *ctx) {
    (void)ctx;
    long wa = ((const edge *)a)->w;
    long wb = ((const edge *)b)->w;
    return (wa > wb) - (wa < wb);
}

int kruskal_mst(int n, const edge *edges, int m, edge *out, long *total, algo_stats *st) {
    if (st) memset(st, 0, sizeof(*st));
    if (total) *total = 0;
    if (n < 0 || m < 0 || (m > 0 && !edges) || (n > 1 && !out)) return -1;
    for (int i = 0; i < m; i++) {
        if (edges[i].u < 0 || edges[i].u >= n || edges[i].v < 0 || edges[i].v >= n) return -3;
    }
    if (n <= 1) return 0;

    /* 1) Copy and sort by weight with our stable merge sort. */
    edge *sorted = NULL;
    if (m > 0) {
        sorted = (edge *)malloc((size_t)m * sizeof(edge));
        if (!sorted) return -2;
        memcpy(sorted, edges, (size_t)m * sizeof(edge));
        algo_stats sort_st = {0};
        if (merge_sort(sorted, (size_t)m, sizeof(edge), edge_weight_cmp, NULL, &sort_st) != 0) {
            free(sorted);
            return -2;
        }
        if (st) st->comparisons = sort_st.comparisons;
    }

    /* 2) Scan edges, accept those that join two different components. */
    dsu d;
    if (dsu_init(&d, n) != 0) {
        free(sorted);
        return -2;
    }
    int count = 0;
    long sum = 0;
    for (int i = 0; i < m && count < n - 1; i++) {
        const edge *e = &sorted[i];
        if (st) st->dsu_finds += 2;
        if (dsu_find(&d, e->u) == dsu_find(&d, e->v)) continue; /* would close a cycle */
        dsu_unite(&d, e->u, e->v);
        if (st) st->dsu_unions++;
        out[count++] = *e;
        sum += e->w;
    }

    dsu_free(&d);
    free(sorted);
    if (total) *total = sum;
    return count;
}
