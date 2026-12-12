#include "algo/heap.h"

#include <stdlib.h>

static void heap_swap(min_heap *h, int i, int j) {
    int a = h->data[i];
    int b = h->data[j];
    h->data[i] = b;
    h->data[j] = a;
    h->pos[b] = i;
    h->pos[a] = j;
}

static bool heap_less(const min_heap *h, int node_a, int node_b, const double *dist) {
    /* Smaller distance has higher priority. Tie-break on node id for determinism. */
    (void)h;
    double da = dist[node_a];
    double db = dist[node_b];
    if (da < db) return true;
    if (da > db) return false;
    return node_a < node_b;
}

static void heap_sift_up(min_heap *h, int idx, const double *dist) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        int nidx = h->data[idx];
        int npar = h->data[parent];
        if (!heap_less(h, nidx, npar, dist)) break;
        heap_swap(h, idx, parent);
        idx = parent;
    }
}

static void heap_sift_down(min_heap *h, int idx, const double *dist) {
    for (;;) {
        int left = idx * 2 + 1;
        int right = left + 1;
        int smallest = idx;
        if (left < h->size && heap_less(h, h->data[left], h->data[smallest], dist)) {
            smallest = left;
        }
        if (right < h->size && heap_less(h, h->data[right], h->data[smallest], dist)) {
            smallest = right;
        }
        if (smallest == idx) break;
        heap_swap(h, idx, smallest);
        idx = smallest;
    }
}

int heap_init(min_heap *h, int node_count) {
    if (!h) return -1;
    h->data = NULL;
    h->pos = NULL;
    h->size = 0;
    h->cap = 0;
    if (node_count < 0) return -2;
    h->data = (int *)malloc((size_t)node_count * sizeof(int));
    h->pos = (int *)malloc((size_t)node_count * sizeof(int));
    if ((!h->data || !h->pos) && node_count > 0) {
        free(h->data);
        free(h->pos);
        h->data = NULL;
        h->pos = NULL;
        return -3;
    }
    h->cap = node_count;
    h->size = 0;
    for (int i = 0; i < node_count; i++) {
        h->pos[i] = -1;
        h->data[i] = -1;
    }
    return 0;
}

void heap_free(min_heap *h) {
    if (!h) return;
    free(h->data);
    free(h->pos);
    h->data = NULL;
    h->pos = NULL;
    h->size = 0;
    h->cap = 0;
}

bool heap_empty(const min_heap *h) {
    return !h || h->size <= 0;
}

int heap_push(min_heap *h, int node, const double *dist) {
    if (!h || !dist) return -1;
    if (node < 0 || node >= h->cap) return -2;
    if (h->pos[node] != -1) {
        /* Already present: treat as decrease-key (safe). */
        heap_decrease_key(h, node, dist);
        return 0;
    }
    if (h->size >= h->cap) return -3;
    int idx = h->size++;
    h->data[idx] = node;
    h->pos[node] = idx;
    heap_sift_up(h, idx, dist);
    return 0;
}

int heap_pop_min(min_heap *h, const double *dist) {
    if (!h || !dist || h->size <= 0) return -1;
    int min_node = h->data[0];
    int last = h->data[h->size - 1];
    h->size--;
    h->pos[min_node] = -1;
    if (h->size > 0) {
        h->data[0] = last;
        h->pos[last] = 0;
        heap_sift_down(h, 0, dist);
    }
    return min_node;
}

void heap_decrease_key(min_heap *h, int node, const double *dist) {
    if (!h || !dist) return;
    if (node < 0 || node >= h->cap) return;
    int idx = h->pos[node];
    if (idx < 0 || idx >= h->size) return;
    heap_sift_up(h, idx, dist);
}
