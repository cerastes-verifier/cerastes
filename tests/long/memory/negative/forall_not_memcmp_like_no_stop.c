// expect: error invariant-preserved @ L28
// mode: c23, c++20
// timeout: 900
// twin: tests/memory/forall_not_memcmp_like.c
// Pins: 0075 item 14 (S61 `s61_c_memcmp_noeq_fail`): the loop does not stop at a difference (`while (i < n)`): the invariant `forall(same_at, a, b, 0, i)` is not preserved: invariant-preserved at the clause
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||` in a read `pure` function's `ensures`), before the code: invariant-preserved at the invariant Moved to tests/long/ in M4.6 session 4 (record 0057: Silicon did not finish within 300 s on GitHub's Linux runner, CI run 50053083070, both modes; 19 s (c23) on the x86-64 workstation; the added timeout line moved the code down, so the blank line after the includes was removed and the expect line stays L28)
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

int my_memcmp(const char *a, const char *b, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && (r == 0) == eq(a, b, 0, n))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(same_at, a, b, (size_t)0, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  if (i == n) {
    return 0;
  }
  int x = a[i];
  int y = b[i];
  if (x < 0) {
    x = x + 256;
  }
  if (y < 0) {
    y = y + 256;
  }
  return x < y ? -1 : 1;
}

int cmp_self(const char *x, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(x, n))
    CERASTES_ENSURES(r, cerastes_reads_range(x, n) && r == 0)
{
  return my_memcmp(x, x, n);
}
