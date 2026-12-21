// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_tie_global.c
// Pins: 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663), item (iv): the claim after the tie of a global's cell made wrong: `g != &buf[0]` after `keep_g()` which leaves `g` in place
// Pre-registered before any run on frozen/p4: `error check` at the marked CHECK, both modes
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
  CERASTES_CHECK(g != &buf[0]);  // <- here
  return 0;
}
