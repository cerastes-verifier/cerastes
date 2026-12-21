// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_owns_cell_ptr_lit.c
// Pins: a check that the pointer cell is still non-null after the callee cleared it: one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void clear(const char **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == NULL)
{
  *pp = NULL;
}

void f(const char **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == NULL)
{
  (void)"abc"[0];
  clear(pp);
  CERASTES_CHECK(*pp != NULL);  // <- here
}

int main(void)
{
  return 0;
}
