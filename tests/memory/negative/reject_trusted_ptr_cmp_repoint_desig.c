// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_reads.c
// Pins: 0037 item 12 as narrowed after Audit P2 (B3: one cell under two place keys through a pointer the contract re-points): two designations of one cell through a re-pointed loaded pointer: `*ppp == pp` then `**ppp == a` and `*pp == b`: an output's place holds a loaded pointer (`**ppp`), which is refused as a designation
// Pre-registered from decision 0037 item 12 as narrowed a third time after Audit P2's B3 (M4.6 session 9, question 663), before any run on frozen/p5: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed (on frozen/p4 the program verifies and returns 1 against `r == 0`: build/m4.6/s9/auditor-report-p2-1.md, probe audit-p2-probes/p/b2g_repoint_desig.c)
#include <cerastes.h>
#include <stddef.h>

char *c1;

void f3(char ***ppp, char **pp, char *a, char *b)
    CERASTES_REQUIRES(cerastes_owns(*ppp) && cerastes_owns(**ppp) && cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*ppp) && cerastes_owns(*pp) && *ppp == pp && **ppp == a && *pp == b);  // <- here

int f(void)
    CERASTES_REQUIRES(cerastes_owns(c1))
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = NULL;
  char **p1 = &c1;
  f3(&p1, &p, &x[1], &y[0]);
  return 1;
}
