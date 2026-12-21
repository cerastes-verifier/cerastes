// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_order_chain.c
// Pins: 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663): an ordering tie over a loaded pointer: `old(*pp) <= *pp` under `owns(*pp)` with `*pp == NULL`: C's answer is true, the model's false (Audit P B2a, the form `old(*pp) <= *pp` has no atom on a parameter root: the input is a loaded pointer)
// Pre-registered from decision 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663), before any run on the new binary (frozen/p3): rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed (on frozen/p2 this program is ACCEPTED and the caller proves the wrong claim: the probe verifies the false claim, build/m4.6/s9/audit-p-probes/p/)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void adv(char **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_old(*pp) <= *pp);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = NULL;
  adv(&p);
  return 1;
}
