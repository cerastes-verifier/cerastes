// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_reads.c
// Pins: 0037 item 12 as narrowed after Audit P2 (B3: one cell under two place keys through a pointer the contract re-points): a global's cell `g == old(g)` and `**ppp == q` where `*ppp == &g` re-points the loaded `*ppp` at the global: one cell under two place keys (the global's own key and a place through a loaded pointer)
// Pre-registered from decision 0037 item 12 as narrowed a third time after Audit P2's B3 (M4.6 session 9, question 663), before any run on frozen/p5: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed (on frozen/p4 the program verifies and returns 1 against `r == 0`: build/m4.6/s9/auditor-report-p2-1.md, probe audit-p2-probes/p/b3g_repoint_global.c)
#include <cerastes.h>
#include <stddef.h>

char *g;
char *c1;

void f6(char ***ppp, char *q)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_owns(*ppp) && cerastes_owns(**ppp))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_owns(*ppp) && *ppp == &g && g == cerastes_old(g) && **ppp == q);  // <- here

int f(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_owns(c1))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char **p1 = &c1;
  g = &x[1];
  f6(&p1, &y[0]);
  g = NULL;
  return 1;
}
