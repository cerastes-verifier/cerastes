// expect: error postcondition @ L33
// mode: c23, c++20
// twin: tests/memory/forall_not_loop_allsame.c
// Pins: 0075 item 14: the result is `false` whatever the loop found: on two equal ranges `eq(a, b, 0, n)` is true (it needs the converse `forall ==> r`, the exit with `i == n`), so the postcondition fails: postcondition at the return (the loop and its invariant are unchanged). Replaces forall_not_loop_allsame_no_stop.c (question 160, audit Q S9: that twin, the loop without the stop at a difference, gave no verdict in 300 s in C++20 and was slow in C23; the same cause is pinned by forall_not_memcmp_like_no_stop.c, 26 s)
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||`, the whole `ensures` clause of a read `pure` function), GO-Q, before any run: postcondition at the return
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *a, const char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool eq(const char *a, const char *b, size_t i, size_t n)
    CERASTES_REQUIRES(i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, !r || cerastes_forall(same_at, a, b, i, n))
    CERASTES_ENSURES(r, r || !cerastes_forall(same_at, a, b, i, n))
    CERASTES_DECREASES(n - i)
{
  return i == n || (a[i] == b[i] && eq(a, b, i + 1, n));
}

bool all_same(const char *a, const char *b, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && r == eq(a, b, 0, n))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(same_at, a, b, (size_t)0, i))
  CERASTES_DECREASES(n - i)
  while (i < n && a[i] == b[i]) {
    i++;
  }
  return false;  // <- here
}
