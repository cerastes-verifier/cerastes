// expect: error invariant-preserved @ L28
// mode: c23, c++20
// twin: tests/memory/forall_not_strcmp_like.c
// Pins: 0075 item 14: the loop does not stop at the terminator (`a[i] == b[i]` only): on equal strings it runs past it and `i <= cerastes_strlen(a)` is not preserved: invariant-preserved at the clause. UNSURE: Silicon may also report the read `a[i]` past the string; the first run settles the expect line (question 160), with the reason written here
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||` in a read `pure` function's `ensures`), before the code: invariant-preserved at the invariant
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

int my_strcmp(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && ((r == 0) == (cerastes_strlen(a) == cerastes_strlen(b) && eq(a, b, 0, cerastes_strlen(a)))))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(a) && i <= cerastes_strlen(b) && cerastes_forall(same_at, a, b, (size_t)0, i))  // <- here
  CERASTES_DECREASES(cerastes_strlen(a) - i)
  while (a[i] == b[i]) {
    i++;
  }
  int x = a[i];
  int y = b[i];
  if (x < 0) {
    x = x + 256;
  }
  if (y < 0) {
    y = y + 256;
  }
  if (x == y) {
    return 0;
  }
  return x < y ? -1 : 1;
}
