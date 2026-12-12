#ifndef ALGO_MERGE_SORT_H
#define ALGO_MERGE_SORT_H

#include <stddef.h>

#include "algorithms.h"

/*
 * merge_sort - generic, stable, top-down merge sort.
 *
 * Purpose:
 *   Sort any array (ints, structs, index arrays) where equal elements must keep
 *   their original relative order. Used by Kruskal (edges by weight), the
 *   leaderboard (score descending, ties stay in chronological order) and the
 *   mission statistics table (sort by any column).
 *
 * Input:
 *   base  - array of n elements, each `size` bytes (may be NULL when n == 0)
 *   cmp   - comparator, see algo_cmp_fn; ctx is passed through
 *   st    - optional counters (comparisons); reset on entry, may be NULL
 *
 * Output:
 *   base is permuted into non-decreasing order w.r.t. cmp. Returns 0 on
 *   success, -1 on invalid arguments, -2 if the buffer cannot be allocated
 *   (base is left unchanged in that case).
 *
 * Data structures:
 *   One scratch buffer of n * size bytes, allocated once per call and shared
 *   by every merge (no per-level allocation).
 *
 * Complexity:
 *   Time:  O(n log n) in the best, average and worst case: the recursion
 *          always halves the range (depth ceil(log2 n)) and each level merges
 *          n elements in total. (Already-ordered halves skip the merge, which
 *          only makes sorted input faster.)
 *   Space: O(n) extra for the buffer + O(log n) recursion stack.
 *
 * Correctness invariant (merge step):
 *   While merging sorted runs L = a[lo..mid) and R = a[mid..hi) into buf,
 *   buf[lo..k) holds the k - lo smallest elements of L u R in sorted order,
 *   and among equal keys every element of L precedes every element of R.
 *   We take from L whenever cmp(L[i], R[j]) <= 0, so equal keys are never
 *   reordered: that is exactly stability. By induction on the range length,
 *   msort(lo, hi) leaves a[lo..hi) sorted and stable.
 */
int merge_sort(void *base, size_t n, size_t size, algo_cmp_fn cmp, void *ctx, algo_stats *st);

#endif /* ALGO_MERGE_SORT_H */
