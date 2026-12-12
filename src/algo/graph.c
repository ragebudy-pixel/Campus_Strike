#include "graph.h"

#include <stdlib.h>
#include <string.h>

void graph_init(graph *g) {
    if (!g) return;
    g->n = 0;
    g->m = 0;
    g->offsets = NULL;
    g->targets = NULL;
    g->weights = NULL;
}

void graph_free(graph *g) {
    if (!g) return;
    free(g->offsets);
    free(g->targets);
    free(g->weights);
    g->offsets = NULL;
    g->targets = NULL;
    g->weights = NULL;
    g->n = 0;
    g->m = 0;
}

int graph_degree(const graph *g, int u) {
    if (!g || !g->offsets || u < 0 || u >= g->n) return 0;
    return g->offsets[u + 1] - g->offsets[u];
}

int graph_build_undirected(graph *g, int node_count, const graph_edge *edges, int edge_count) {
    if (!g) return -1;
    graph_free(g);
    graph_init(g);

    if (node_count < 0 || edge_count < 0) return -2;
    if (edge_count > 0 && !edges) return -2;

    g->n = node_count;
    g->offsets = (int *)calloc((size_t)node_count + 1u, sizeof(int));
    if (!g->offsets) {
        graph_init(g);
        return -3;
    }
    if (node_count == 0) {
        g->m = 0;
        return 0;
    }

    /* Validate edges and count degrees (undirected => both ways). */
    for (int i = 0; i < edge_count; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        if (u < 0 || u >= node_count || v < 0 || v >= node_count) {
            graph_free(g);
            graph_init(g);
            return -4;
        }
        g->offsets[u + 1]++;
        g->offsets[v + 1]++;
    }

    /* Prefix sum. */
    for (int i = 0; i < node_count; i++) {
        g->offsets[i + 1] += g->offsets[i];
        if (g->offsets[i + 1] < g->offsets[i]) { /* overflow guard */
            graph_free(g);
            graph_init(g);
            return -5;
        }
    }

    g->m = g->offsets[node_count];
    if (g->m < 0) {
        graph_free(g);
        graph_init(g);
        return -5;
    }

    g->targets = (int *)malloc((size_t)g->m * sizeof(int));
    g->weights = (double *)malloc((size_t)g->m * sizeof(double));
    if ((!g->targets || !g->weights) && g->m > 0) {
        graph_free(g);
        graph_init(g);
        return -3;
    }

    /* Fill adjacency using per-node cursors. */
    int *cursor = (int *)malloc((size_t)node_count * sizeof(int));
    if (!cursor && node_count > 0) {
        graph_free(g);
        graph_init(g);
        return -3;
    }
    for (int i = 0; i < node_count; i++) cursor[i] = g->offsets[i];

    for (int i = 0; i < edge_count; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        double w = edges[i].w;

        int iu = cursor[u]++;
        g->targets[iu] = v;
        g->weights[iu] = w;

        int iv = cursor[v]++;
        g->targets[iv] = u;
        g->weights[iv] = w;
    }

    free(cursor);
    return 0;
}
