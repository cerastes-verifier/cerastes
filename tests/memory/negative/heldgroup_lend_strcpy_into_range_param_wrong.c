// expect: error check @ L16
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_strcpy_into_range_param.c
// Pins: a check that the third byte is 'd' after copying "abc": one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void f(char *m, int n)
    CERASTES_REQUIRES(4 <= n && cerastes_owns_range(m, n))
    CERASTES_ENSURES(cerastes_owns_range(m, n))
{
  (void)n;
  strcpy(m, "abc");
  CERASTES_CHECK(m[2] == 'd');  // <- here
}

int main(void)
{
  return 0;
}
