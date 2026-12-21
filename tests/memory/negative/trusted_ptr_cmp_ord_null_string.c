// expect: rejected cerastes-string @ L18
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_ord_atom_nonnull.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663, narrowed after Audit P): the ordering designation is accepted only where the input's parameter has an unguarded `string` atom in the `requires`, because that atom cannot be given a null pointer (with null arguments C++'s `p <= r` is true and the model's false). Here the atom `cerastes_string(p)` is called with a null pointer held in a variable: the string atom accepts only a pointer with a declared root (a named buffer), so the call is refused (first run on frozen/p2 said so: CORRECTED from `error permission`, question 160)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, narrowed after Audit P), before any run: rejected cerastes-string at the call (a null variable has no declared root; the first guess `error permission` was wrong: first run, question 160), both modes (the atom is not this rule's code: run on frozen/p2; a kind that accepts a null pointer here is a STOP, the ordering rule rests on it)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void use(const char *p)
    CERASTES_REQUIRES(cerastes_string(p))
    CERASTES_ENSURES(cerastes_string(p));

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  const char *p = NULL;
  use(p);  // <- here
  return 1;
}
