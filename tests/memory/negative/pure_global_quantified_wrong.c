// expect: error precondition @ L28
// expect: error precondition @ L33
// expect: error precondition @ L39
// expect: error precondition @ L51
// mode: c23, c++20
// twin: tests/memory/pure_global_quantified.c
// Pins: 0082 items 7 and 10 (F3) twin: contracts whose one fault is that the callee's quantified clause is not established at g (the f__wf row of that clause): `no_fact_ensures` and `no_fact_requires` have nothing about g, `owns_keeps_nothing` has the clause in its requires and applies the function after the call under owns(g); `wrong_element` checks an application over g that holds -1
// Pre-registered from record 0082 item 10 (F3) and T-S (g_appq_row_right), before the code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int firstnn(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, r >= 0)
{
  return a[0];
}

int g[4];

void no_fact_ensures(void)
    CERASTES_REQUIRES(cerastes_reads(g))
    CERASTES_ENSURES(cerastes_reads(g) && firstnn(g, 4) >= 0) // <- wfe
{
}

void no_fact_requires(void)
    CERASTES_REQUIRES(cerastes_reads(g) && firstnn(g, 4) >= 0) // <- wfr
{
}

void owns_keeps_nothing(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_forall(nonneg, g, 4))
    CERASTES_ENSURES(cerastes_owns(g) && firstnn(g, 4) >= 0) // <- kept
{
}

void wrong_element(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g[0] = 1;
  g[1] = -1;
  g[2] = 3;
  g[3] = 4;
  CERASTES_CHECK(firstnn(g, 4) >= 0); // <- chk
}
