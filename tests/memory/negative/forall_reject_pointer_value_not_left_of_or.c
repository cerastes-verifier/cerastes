// expect: rejected cerastes-unsupported_annotation @ L21
// expect: rejected cerastes-unsupported_annotation @ L28
// mode: c23, c++20
// twin: tests/memory/forall_pointer_loads_positions.c
// Pins: record 0086 item 8, question 2239: on the left of `||` in a contract, a quantifier whose function converts a pointer argument to a truth value (`!q`, `!a`) is refused at its line
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-8), before its first run
#include <cerastes.h>

CERASTES_PURE bool g(int i, const int *a, int n, const int *q)
{
  return !(0 <= i && i < n) || ((!q) && a[i] >= 0);
}

CERASTES_PURE bool h(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || (!!a && a[i] >= 0);
}

void f(const int *a, const int *q, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && c > 0)
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && (cerastes_forall(g, a, 2, q) || c > 0))
{
  (void)a;
  (void)q;
}

void of_the_base(const int *a, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && (cerastes_forall(h, a, 2) || c > 0))
    CERASTES_ENSURES(cerastes_reads_range(a, 2))
{
  (void)a;
  (void)c;
}
