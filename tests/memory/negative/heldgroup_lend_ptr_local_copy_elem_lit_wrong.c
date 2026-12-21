// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_ptr_local_copy_elem_lit.c
// Pins: a check of p[1] == 8 after the callee wrote 7 through the copy: one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

void f(int *p, int n)
    CERASTES_REQUIRES(2 <= n && n < 100 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[1] == 7)
{
  (void)"abc"[0];
  (void)n;
  int *r = p + 1;
  set(r);
  CERASTES_CHECK(p[1] == 8);  // <- here
}

int main(void)
{
  return 0;
}
