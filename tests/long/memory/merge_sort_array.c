// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 462 (option 1, the sortedness-only merge sort written for cerastes; VeriFast's mergesort_and_binarysearch.c also proves the permutation, which needs an array's values as a sequence: M8) and record 0065 items 16, 17, 19 (Part H1, S3): `merge(a, n, m)` takes `a[0..m)` sorted and `a[m..n)` sorted (the pure predicate `sorted_from` with an offset parameter: a quantifier at `a + m` is rejected, question 536), ALLOCATES the temporary `tmp = malloc(n * sizeof(int))`, zero-fills it by a loop whose invariant states `cerastes_forall(zero_at, tmp, z)` (so every slot has a value before the borrow: a `ref_to_uninit` marker would forbid the helpers' `requires` and `ensures` from reading `tmp`, record 0042 item 6), fills it by the recursive helper `merge_rec` (one call per output slot), copies it back by the recursive helper `copy_rec` and `free(tmp)`; the helpers BORROW the block through `cerastes_owns_range(tmp, n)` (record 0065, "A borrow of the block is no new rule"); `merge_sort` recurses on `a` and, through the local `r = a + m` (record 0065 Part C), on the right half. The helpers recurse instead of looping because the loop forms did not verify within 300 s on today's build (test-mutator-2's probes; the same two helpers with `tmp` a parameter verify in 36 s in both modes); the native program's stack depth is O(n) in the helpers, which a test of a handful of elements does not feel (a tutorial text that presents it must say so)
// Pre-registered from record 0065 items 16, 17 and 19 and question 462, before any run; verifies in both modes; UNSURE: (a) THE TIME with the heap temporary (36 s measured with `tmp` a parameter, c23 and c++20), (b) the zero-fill loop's quantified invariant giving every slot a value (and restating the facts about `a` that the loop would otherwise lose: the probe w1.c verified, p1.c did not), so that `tmp` is a plain `cerastes_owns_range(tmp, n)` parameter of both helpers (the ruling: the `ref_to_uninit` form is refused by record 0042 item 6 when the contract reads `tmp`), (c) whether `free(tmp)` is accepted after the callees return their `cerastes_owns_range(tmp, n)` (the token stays with the caller), (d) `abort()` after the null test as the failure path
// timeout: 900
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool sorted_at(int k, const int *a, int n)
{
  return !(0 <= k && k < n - 1) || a[k] <= a[k + 1];
}

CERASTES_PURE bool sorted_from(int k, const int *a, int lo, int n)
{
  return !(lo <= k && k < n - 1) || a[k] <= a[k + 1];
}

CERASTES_PURE bool zero_at(int k, const int *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 0;
}

void merge_rec(int *a, int n, int m, int *tmp, int i, int j, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && 0 <= i && i <= m && m <= j && j <= n && k == i + (j - m) && cerastes_forall(sorted_at, a, m) && cerastes_forall(sorted_from, a, m, n) && cerastes_forall(sorted_at, tmp, k) && (k == 0 || i >= m || tmp[k - 1] <= a[i]) && (k == 0 || j >= n || tmp[k - 1] <= a[j]))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && cerastes_forall(sorted_at, tmp, n))
    CERASTES_DECREASES(n - k)
{
  if (k >= n) {
    return;
  }
  if (i < m && (j >= n || a[i] <= a[j])) {
    tmp[k] = a[i];
    merge_rec(a, n, m, tmp, i + 1, j, k + 1);
  } else {
    tmp[k] = a[j];
    merge_rec(a, n, m, tmp, i, j + 1, k + 1);
  }
}

void copy_rec(int *a, int n, int *tmp, int c)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && 0 <= c && c <= n && cerastes_forall(sorted_at, tmp, n) && cerastes_forall(sorted_at, a, c) && (c == 0 || a[c - 1] == tmp[c - 1]))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_owns_range(tmp, n) && cerastes_forall(sorted_at, a, n))
    CERASTES_DECREASES(n - c)
{
  if (c >= n) {
    return;
  }
  a[c] = tmp[c];
  copy_rec(a, n, tmp, c + 1);
}

void merge(int *a, int n, int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && 0 <= m && m <= n && cerastes_forall(sorted_at, a, m) && cerastes_forall(sorted_from, a, m, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(sorted_at, a, n))
{
  int *tmp = (int *)malloc(n * sizeof(int));
  if (tmp == NULL) {
    abort();
  }
  int z = 0;
  CERASTES_INVARIANT(0 <= z && z <= n && cerastes_forall(zero_at, tmp, z) && cerastes_forall(sorted_at, a, m) && cerastes_forall(sorted_from, a, m, n))
  CERASTES_DECREASES(n - z)
  while (z < n) {
    tmp[z] = 0;
    z = z + 1;
  }
  merge_rec(a, n, m, tmp, 0, m, 0);
  copy_rec(a, n, tmp, 0);
  free(tmp);
}

void merge_sort(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(sorted_at, a, n))
    CERASTES_DECREASES(n)
{
  if (n <= 1) {
    return;
  }
  int m = n / 2;
  merge_sort(a, m);
  int *r = a + m;
  merge_sort(r, n - m);
  merge(a, n, m);
}
