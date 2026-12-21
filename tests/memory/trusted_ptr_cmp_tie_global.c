// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663), item (iv): a frame tie of a global's own cell, `g == old(g)` under `owns(g)`: the function leaves the global pointer in place, and the caller's `g == &buf[0]` after the call is proved from it. Positive twin of the `tie_global_claim` must-fail and of the refusal negative/reject_trusted_ptr_cmp_tie_global_desig.c (the same tie joined to a designation of the same cell)
// Pre-registered before any run on frozen/p4: verifies in both modes (frozen/p3 refuses the tie of a global's cell: the form p4 accepts)
#include <cerastes.h>
#include <stddef.h>

static char buf[1] = {5};
[[maybe_unused]] static char *g = NULL;

void keep_g(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == cerastes_old(g));

int main(void)
{
  g = &buf[0];
  keep_g();
  CERASTES_CHECK(g == &buf[0]);
  return 0;
}
