#include "algorithms.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "algo/heap.h"

static void stats_reset(algo_stats *st) {
    if (!st) return;
    memset(st, 0, sizeof(*st));
}

int dijkstra(const graph *g, int src, double *dist, int *prev, algo_stats *st) {
    stats_reset(st);
    if (!g || !dist || !prev) return -1;
    if (g->n < 0) return -2;
    if (g->n > 0 && (!g->offsets || (g->m > 0 && (!g->targets || !g->weights)))) return -2;
    if (src < 0 || src >= g->n) return -3;

    for (int i = 0; i < g->n; i++) {
        dist[i] = INFINITY;
        prev[i] = -1;
    }
    if (g->n == 0) return 0;

    min_heap h;
    if (heap_init(&h, g->n) != 0) return -4;

    dist[src] = 0.0;
    prev[src] = -1;
    if (heap_push(&h, src, dist) != 0) {
        heap_free(&h);
        return -5;
    }
    if (st) st->heap_pushes++;

    while (!heap_empty(&h)) {
        int u = heap_pop_min(&h, dist);
        if (u < 0) break;
        if (st) st->heap_pops++;

        double du = dist[u];
        if (isinf(du)) continue;

        int start = g->offsets[u];
        int end = g->offsets[u + 1];
        if (start < 0) start = 0;
        if (end > g->m) end = g->m;
        for (int ei = start; ei < end; ei++) {
            int v = g->targets[ei];
            double w = g->weights[ei];
            if (v < 0 || v >= g->n) continue;
            if (w < 0.0 || isnan(w)) continue; /* Dijkstra requires non-negative weights */
            double nd = du + w;
            if (nd < dist[v]) {
                dist[v] = nd;
                prev[v] = u;
                if (st) st->relaxations++;
                if (h.pos[v] == -1) {
                    if (heap_push(&h, v, dist) == 0) {
                        if (st) st->heap_pushes++;
                    }
                } else {
                    heap_decrease_key(&h, v, dist);
                }
            }
        }
    }

    heap_free(&h);
    return 0;
}

int path_reconstruct(const int *prev, int src, int dst, int *out, int cap) {
    if (!prev || !out || cap <= 0) return -1;
    if (src < 0 || dst < 0) return -1;

    if (src == dst) {
        out[0] = src;
        return 1;
    }

    /* Count path length (dst -> src). */
    int len = 0;
    int cur = dst;
    int guard = 0;
    while (cur != -1) {
        len++;
        if (cur == src) break;
        cur = prev[cur];
        guard++;
        if (guard > 10000000) return -1; /* cycle/invalid prev safety */
    }
    if (cur != src) return -1;
    if (len > cap) return -1;

    /* Fill reverse. */
    cur = dst;
    for (int i = len - 1; i >= 0; i--) {
        out[i] = cur;
        if (cur == src) break;
        cur = prev[cur];
    }
    return len;
}
