// expect: error division-by-zero @ L29
// expect: error division-by-zero @ L38
// expect: error division-by-zero @ L47
// expect: error division-by-zero @ L55
// expect: error postcondition @ L63
// expect: error precondition @ L75
// mode: c23, c++20
// twin: tests/memory/forall_global_contract.c
// Pins: 0082 item 5 (F3) twin: a global array's family takes no formal's facts and gives none (`formal_only`: the clause over p says nothing about g[0], though the formal p is number 0 and so was a global's node before Part K; `global_only`: the other way round); two globals are two families, whichever way they are used: in a division (`other_global`), in an ensures by quantifier (`other_global_ensures`) and at a call (`other_global_call`), so that a tool that read one global as another everywhere alike would verify these (record 0082 item 11: the lint cannot see it); owns(g) keeps nothing over the call, so the ensures' division may be by zero (`owns_keeps_nothing`)
// Pre-registered from record 0082 item 5 (F3), before the code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE bool div_ok(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || 100 / a[i] >= 0;
}

int g[4];
int h[4];

int formal_only(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2) && cerastes_reads(g) && cerastes_forall(pos_at, p, 2))
    CERASTES_REQUIRES(100 / g[0] >= 0) // <- formal
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && cerastes_reads(g) && r == 1)
{
  (void)p;
  return 1;
}

int global_only(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2) && cerastes_reads(g) && cerastes_forall(pos_at, g, 2))
    CERASTES_REQUIRES(100 / p[0] >= 0) // <- global
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && cerastes_reads(g) && r == 1)
{
  (void)p;
  return 1;
}

int other_global(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_reads(h) && cerastes_forall(pos_at, g, 2))
    CERASTES_REQUIRES(100 / h[0] >= 0) // <- other
    CERASTES_ENSURES(r, cerastes_reads(g) && cerastes_reads(h) && r == 1)
{
  return 1;
}

void owns_keeps_nothing(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_forall(pos_at, g, 4))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(div_ok, g, 4)) // <- owns
{
}

void other_global_ensures(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_reads(h) && cerastes_forall(pos_at, g, 4))
    CERASTES_ENSURES(cerastes_reads(g) && cerastes_reads(h) && cerastes_forall(pos_at, h, 4))
{
} // <- otherq

void needs_h(void)
    CERASTES_REQUIRES(cerastes_reads(h) && cerastes_forall(pos_at, h, 4))
    CERASTES_ENSURES(cerastes_reads(h))
{
}

void other_global_call(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_reads(h) && cerastes_forall(pos_at, g, 4))
    CERASTES_ENSURES(cerastes_reads(g) && cerastes_reads(h))
{
  needs_h(); // <- otherc
}
