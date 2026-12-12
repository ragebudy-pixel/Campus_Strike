#include "algo/merge_sort.h"

#include <stdlib.h>
#include <string.h>

typedef struct msort_ctx {
    unsigned char *a;   /* array being sorted */
    unsigned char *buf; /* scratch, same size as a */
    size_t size;
    algo_cmp_fn cmp;
    void *ctx;
    algo_stats *st;
} msort_ctx;

static int ms_cmp(const msort_ctx *m, const unsigned char *pa, const unsigned char *pb) {
    if (m->st) m->st->comparisons++;
    return m->cmp(pa, pb, m->ctx);
}

/* Merge sorted runs a[lo..mid) and a[mid..hi) through buf back into a. */
static void ms_merge(const msort_ctx *m, size_t lo, size_t mid, size_t hi) {
    const size_t sz = m->size;
    size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        /* <= 0 takes from the left run on ties: this is what makes it stable. */
        if (ms_cmp(m, m->a + i * sz, m->a + j * sz) <= 0) {
            memcpy(m->buf + k * sz, m->a + i * sz, sz);
            i++;
        } else {
            memcpy(m->buf + k * sz, m->a + j * sz, sz);
            j++;
        }
        k++;
    }
    if (i < mid) memcpy(m->buf + k * sz, m->a + i * sz, (mid - i) * sz);
    else if (j < hi) memcpy(m->buf + k * sz, m->a + j * sz, (hi - j) * sz);
    memcpy(m->a + lo * sz, m->buf + lo * sz, (hi - lo) * sz);
    if (m->st) m->st->moves += 2 * (long long)(hi - lo); /* into buf, then back */
}

static void ms_sort(const msort_ctx *m, size_t lo, size_t hi) {
    if (hi - lo < 2) return;
    size_t mid = lo + (hi - lo) / 2;
    ms_sort(m, lo, mid);
    ms_sort(m, mid, hi);
    /* Halves already in order: nothing to merge (keeps stability, saves work). */
    if (ms_cmp(m, m->a + (mid - 1) * m->size, m->a + mid * m->size) <= 0) return;
    ms_merge(m, lo, mid, hi);
}

int merge_sort(void *base, size_t n, size_t size, algo_cmp_fn cmp, void *ctx, algo_stats *st) {
    if (st) memset(st, 0, sizeof(*st));
    if (!cmp || size == 0 || (n > 0 && !base)) return -1;
    if (n < 2) return 0;
    if (n > ((size_t)-1) / size) return -1; /* n * size overflow */

    unsigned char *buf = (unsigned char *)malloc(n * size);
    if (!buf) return -2;

    msort_ctx m = {(unsigned char *)base, buf, size, cmp, ctx, st};
    ms_sort(&m, 0, n);
    free(buf);
    return 0;
}
