// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/forall_not_caller_differ.c
// Pins: 0075 item 14: the caller claims `a[0] != b[0]` from `!eq(a, b, 0, n)` and `n > 0`: the ranges may differ only later, so the claim is not provable: check
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||` in a read `pure` function's `ensures`), before the code: check at the check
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

size_t nonempty(const char *a, const char *b, size_t n)
    CERASTES_REQUIRES(n > 0 && cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && !eq(a, b, 0, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && r > 0)
{
  CERASTES_CHECK(a[0] != b[0]);  // <- here
  (void)a;
  (void)b;
  return n;
}

void differ_locals(void)
{
  char a[2] = {1, 2};
  char b[2] = {1, 3};
  CERASTES_CHECK(!eq(a, b, 0, 2));
  (void)a[0];
  (void)b[0];
}
