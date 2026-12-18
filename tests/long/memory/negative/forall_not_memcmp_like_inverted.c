// expect: error postcondition @ L33
// mode: c23, c++20
// timeout: 900
// twin: tests/memory/forall_not_memcmp_like.c
// Pins: 0075 item 14: the result is `i == n` (1 when equal, 0 when different, the opposite of memcmp): `(r == 0) == eq(..)` fails on both paths: postcondition at the return
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||` in a read `pure` function's `ensures`), before the code: postcondition at the return Moved to tests/long/ in M4.6 session 6 (record 0057, question 646: about 170 s of the 300 s limit on a quiet machine, timed out in a loaded full check; the added timeout line moved the code down, so the blank line after the includes was removed and the expect line stays)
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
  CERASTES_INVARIANT(i <= n && cerastes_forall(same_at, a, b, (size_t)0, i))
  CERASTES_DECREASES(n - i)
  while (i < n && a[i] == b[i]) {
    i++;
  }
  return i == n;  // <- here
}

int cmp_self(const char *x, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(x, n))
    CERASTES_ENSURES(r, cerastes_reads_range(x, n) && r == 0)
{
  return my_memcmp(x, x, n);
}
