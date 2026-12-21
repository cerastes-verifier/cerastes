// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_ord_atom_nonnull.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663, narrowed after Audit P): the ordering designation is accepted only where the input's parameter has an unguarded `reads` atom in the `requires`, because that atom cannot be given a null pointer (with null arguments C++'s `p <= r` is true and the model's false). Here the atom `cerastes_reads(*p)` is called with a null pointer held in a variable: the call must fail
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, narrowed after Audit P), before any run: error permission at the call (the null pointer owns/reads nothing), both modes (the atom is not this rule's code: run on frozen/p2; a kind that accepts a null pointer here is a STOP, the ordering rule rests on it)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void use(char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char *p = NULL;
  use(p);  // <- here
  return 1;
}
