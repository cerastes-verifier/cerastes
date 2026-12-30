// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/forall_do_while.c
// Pins: record 0086 item 8 (c): the quantifier reads one element past the range
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void use(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n >= 0 && n <= 100 && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  CERASTES_INVARIANT(n >= 0 && cerastes_forall(nonneg, a, n + 1))
  do {
    (void)a;
  } while (0);
  (void)n;
}

void under_guard(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n >= 0 && n <= 100 && (n == 0 || cerastes_forall(nonneg, a, n)))
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  CERASTES_INVARIANT(n == 0 || cerastes_forall(nonneg, a, n))
  do {
    (void)a;
  } while (0);
  (void)n;
}
