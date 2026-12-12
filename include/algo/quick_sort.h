#ifndef ALGO_QUICK_SORT_H
#define ALGO_QUICK_SORT_H

#include <stddef.h>

#include "algorithms.h"

/*
 * quick_sort - generic in-place quick sort (NOT stable).
 *
 * Purpose:
 *   Fast in-place ordering where stability is not needed: the Upgrade Shop
 *   and Weapon Select lists (index arrays ordered by a game-aware comparator).
 *
 * Input:
 *   base  - array of n elements, each `size` bytes (may be NULL when n == 0)
 *   cmp   - comparator, see algo_cmp_fn; ctx is passed through
 *   st    - optional counters (comparisons); reset on entry, may be NULL
 *
 * Output:
 *   base permuted into non-decreasing order w.r.t. cmp. Returns 0 on success,
 *   -1 on invalid arguments, -2 if a pivot buffer cannot be allocated
 *   (only for elements larger than 64 bytes).
 *
 * Data structures / technique:
 *   - Median-of-three pivot: a[lo], a[mid], a[hi-1] are put in order and the
 *     middle one is copied out as the pivot value p.
 *   - Three-way partition (Bentley-McIlroy) into  < p | == p | > p, so runs
 *     of equal keys are finished in a single pass. It scans from both ends
 *     (like Hoare), parks keys equal to p at the two ends, then swaps them
 *     into the middle. Scanning from both ends keeps ordered runs ordered; a
 *     one-sided Dutch-flag scan rotates the "> p" part, after which
 *     median-of-three keeps choosing the 2nd-smallest key and sorted input
 *     degrades to O(n^2) (we measured this: 5.9 s for 10^6 sorted ints).
 *   - Tail-call elimination: recurse into the SMALLER outer part and loop on
 *     the larger one, so the recursion depth is at most log2(n).
 *   - Ranges of <= 16 elements are finished with insertion sort.
 *
 * Complexity:
 *   Time:  O(n log n) on average (and for sorted, reversed and all-equal
 *          input, which median-of-three and the 3-way partition handle).
 *          Worst case O(n^2): the pivot rule is deterministic, so an adversarial
 *          "median-of-three killer" permutation can make every partition split
 *          off only a constant number of elements (e.g. the median of the three
 *          samples is always the 2nd-smallest value of the range). Few distinct
 *          keys can NOT cause it (they collapse into the == p band).
 *   Space: O(1) extra data + O(log n) recursion stack, even in the worst case
 *          (we only ever recurse into the smaller side, which is <= half).
 *
 * Correctness invariant (partition loop, indices inclusive):
 *   a[lo..p) == p | a[p..i) < p | a[i..j] unexamined | a(j..r] > p | a(r..hi) == p
 *   Every step either grows one of the four classified blocks or swaps an
 *   out-of-place pair (a[i] > p, a[j] < p), so the unexamined window shrinks
 *   and the invariant holds. When it is empty, the two == blocks are swapped
 *   into the middle: < p | == p | > p, the == band is in its final place, and
 *   sorting the two outer parts independently sorts the whole range
 *   (induction on size).
 */
int quick_sort(void *base, size_t n, size_t size, algo_cmp_fn cmp, void *ctx, algo_stats *st);

#endif /* ALGO_QUICK_SORT_H */
