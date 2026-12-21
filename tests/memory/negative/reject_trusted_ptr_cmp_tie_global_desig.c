// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_global.c
// Pins: 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663), item (iv)'s chain rule: the tie of a global's cell `g == old(g)` joined to a designation of the same cell, `g == q`: two designations of one place (the tie is a designation of `P`): the caller could prove the model's `q == old(g)` where C may not
// Pre-registered before any run on frozen/p4: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed (first run on frozen/p2, which still has the tie of any place: also refused there, by the chain rule: the tie is a designation of the cell)
#include <cerastes.h>
#include <stddef.h>

static char buf[2] = {5, 6};
[[maybe_unused]] static char *g = NULL;

void keep_to(char *q)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == cerastes_old(g) && g == q);  // <- here

int main(void)
{
  g = &buf[1];
  keep_to(&buf[0]);
  return 0;
}
