#include "algo/quick_sort.h"

#include <stdlib.h>
#include <string.h>

#define QS_INSERTION_CUTOFF 16
#define QS_SMALL_PIVOT 64

typedef struct qsort_ctx {
    unsigned char *a;
    size_t size;
    algo_cmp_fn cmp;
    void *ctx;
    algo_stats *st;
    unsigned char *pivot; /* holds a copy of the pivot value */
} qsort_ctx;

#define QS_AT(q, i) ((q)->a + (i) * (q)->size)

static int qs_cmp(const qsort_ctx *q, const void *x, const void *y) {
    if (q->st) q->st->comparisons++;
    return q->cmp(x, y, q->ctx);
}

static void qs_swap(const qsort_ctx *q, size_t i, size_t j) {
    if (i == j) return;
    if (q->st) q->st->moves += 3; /* t = x; x = y; y = t */
    unsigned char *x = QS_AT(q, i);
    unsigned char *y = QS_AT(q, j);
    for (size_t b = 0; b < q->size; b++) {
        unsigned char t = x[b];
        x[b] = y[b];
        y[b] = t;
    }
}

static void qs_insertion(const qsort_ctx *q, size_t lo, size_t hi) {
    for (size_t i = lo + 1; i < hi; i++) {
        for (size_t j = i; j > lo && qs_cmp(q, QS_AT(q, j - 1), QS_AT(q, j)) > 0; j--) qs_swap(q, j - 1, j);
    }
}

/* Swaps the blocks [a, a+len) and [b, b+len). */
static void qs_swap_block(const qsort_ctx *q, size_t a, size_t b, size_t len) {
    for (size_t k = 0; k < len; k++) qs_swap(q, a + k, b + k);
}

/* Sorts [lo, hi). Recursion only on the smaller part => depth <= log2(n). */
static void qs_sort(const qsort_ctx *q, size_t lo, size_t hi) {
    while (hi - lo > QS_INSERTION_CUTOFF) {
        /* Median of three: order a[lo] <= a[mid] <= a[hi-1], then move the
         * median to a[lo] and copy it out as the pivot value p. a[hi-1] >= p. */
        size_t mid = lo + (hi - lo) / 2;
        if (qs_cmp(q, QS_AT(q, mid), QS_AT(q, lo)) < 0) qs_swap(q, mid, lo);
        if (qs_cmp(q, QS_AT(q, hi - 1), QS_AT(q, lo)) < 0) qs_swap(q, hi - 1, lo);
        if (qs_cmp(q, QS_AT(q, hi - 1), QS_AT(q, mid)) < 0) qs_swap(q, hi - 1, mid);
        qs_swap(q, lo, mid);
        memcpy(q->pivot, QS_AT(q, lo), q->size);
        if (q->st) q->st->moves++;

        /*
         * Three-way partition (Bentley-McIlroy). Scanning from both ends keeps
         * already-ordered runs in order (a one-sided Dutch-flag scan would
         * reverse/rotate them and let sorted input degrade to O(n^2)).
         * Loop invariant (i, j inclusive):
         *   [lo, p) == pivot | [p, i) < pivot | [i, j] unknown |
         *   (j, r] > pivot   | (r, hi) == pivot
         */
        size_t p = lo + 1, i = lo + 1, r = hi - 1;
        size_t j = hi - 1; /* may step below i; use signed-safe checks */
        for (;;) {
            while (i <= j) {
                int c = qs_cmp(q, QS_AT(q, i), q->pivot);
                if (c > 0) break;
                if (c == 0) qs_swap(q, p++, i);
                i++;
            }
            while (i <= j) {
                int c = qs_cmp(q, QS_AT(q, j), q->pivot);
                if (c < 0) break;
                if (c == 0) qs_swap(q, j, r--);
                j--;
            }
            if (i > j) break;
            qs_swap(q, i++, j--);
        }
        /* Now [lo,p) ==, [p,i) <, [i,r] >, (r,hi) ==. Move the equal blocks
         * into the middle: final layout  < | == | >. */
        size_t n_less = i - p;
        size_t n_greater = r + 1 - i;
        size_t s = (p - lo < n_less) ? p - lo : n_less;
        qs_swap_block(q, lo, i - s, s);
        s = (hi - 1 - r < n_greater) ? hi - 1 - r : n_greater;
        qs_swap_block(q, i, hi - s, s);
        size_t lt = lo + n_less;     /* [lo, lt)  < pivot */
        size_t gt = hi - n_greater;  /* [gt, hi)  > pivot */

        /* Recurse into the smaller side, iterate on the larger one. */
        if (lt - lo < hi - gt) {
            qs_sort(q, lo, lt);
            lo = gt;
        } else {
            qs_sort(q, gt, hi);
            hi = lt;
        }
    }
    qs_insertion(q, lo, hi);
}

int quick_sort(void *base, size_t n, size_t size, algo_cmp_fn cmp, void *ctx, algo_stats *st) {
    if (st) memset(st, 0, sizeof(*st));
    if (!cmp || size == 0 || (n > 0 && !base)) return -1;
    if (n < 2) return 0;

    unsigned char small[QS_SMALL_PIVOT];
    unsigned char *pivot = small;
    if (size > sizeof(small)) {
        pivot = (unsigned char *)malloc(size);
        if (!pivot) return -2;
    }

    qsort_ctx q = {(unsigned char *)base, size, cmp, ctx, st, pivot};
    qs_sort(&q, 0, n);

    if (pivot != small) free(pivot);
    return 0;
}
