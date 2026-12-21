// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_reads.c
// Pins: 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663): a frame tie through a pointer another parameter's place may alias: `**ppp == old(**ppp)` beside `*pp == q`, with `requires(*ppp == pp)`: `**ppp` is the cell `*pp`; the cell `*ppp` is only read (not owned), so the tie of a loaded prefix is not a tie of an owned canonical place
// Pre-registered from decision 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663), before any run on the new binary (frozen/p3): rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed (on frozen/p2 this program is ACCEPTED and the caller proves the wrong claim: the probe verifies the false claim, build/m4.6/s9/audit-p-probes/p/)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void tie(char **pp, char ***ppp, char *q)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_reads(*ppp) && *ppp == pp)
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_reads(*ppp) && **ppp == cerastes_old(**ppp) && *pp == q);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1];
  char **pp = &p;
  tie(&p, &pp, &y[0]);
  return 1;
}
