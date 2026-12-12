#ifndef ALGO_HEAP_H
#define ALGO_HEAP_H

#include <stdbool.h>

/*
 * Binary min-heap keyed by external distance array.
 *
 * The heap stores node indices. "dist" is an external array of length >= node_count
 * and pos[node] gives the node's index in the heap array, or -1 if absent.
 *
 * Complexity:
 *   push / decrease_key / pop_min: O(log V)
 *   Space: O(V) for heap storage and position index.
 */
typedef struct min_heap {
    int *data; /* heap array of node ids, length cap */
    int *pos;  /* pos[node] = index in data[], or -1; length cap */
    int size;
    int cap;
} min_heap;

/* Initializes heap for node_count nodes. Allocates internal arrays.
 * Returns 0 on success, non-zero on failure. */
int heap_init(min_heap *h, int node_count);

/* Frees heap arrays and resets state. Safe on NULL/empty. */
void heap_free(min_heap *h);

bool heap_empty(const min_heap *h);

/* Inserts node if not present. Returns 0 on success. */
int heap_push(min_heap *h, int node, const double *dist);

/* Returns min-distance node, or -1 if empty. */
int heap_pop_min(min_heap *h, const double *dist);

/* Decreases key after dist[node] was reduced. No-op if node not in heap. */
void heap_decrease_key(min_heap *h, int node, const double *dist);

#endif /* ALGO_HEAP_H */
