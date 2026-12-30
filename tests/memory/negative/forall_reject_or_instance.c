// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/forall_left_of_or.c
// Pins: record 0086 item 8: `forall || instance`: the right side of a left quantifier holds no predicate instance
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PREDICATE bool held(int *p);
CERASTES_PREDICATE bool held(int *p)
{
  return cerastes_owns(*p);
}

void use(const int *a, int n, int *p)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && (cerastes_forall(nonneg, a, n) || held(p)))
{
  (void)a;
  (void)n;
  (void)p;
}
