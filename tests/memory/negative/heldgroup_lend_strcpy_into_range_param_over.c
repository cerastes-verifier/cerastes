// expect: error permission @ L16
// expect: error permission @ L16
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_strcpy_into_range_param.c
// Pins: the range holds 3 bytes and "abc" needs 4: two permission errors at the call, both reported for the one cause (the baseline run of the same shape, without the lend limit, prints the two: `calls strcpy, which needs to own the range` and `passes a range and a range to strcpy, which may be one object`)
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: permission, permission at the marked lines, no internal check
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void f(char *m, int n)
    CERASTES_REQUIRES(3 <= n && cerastes_owns_range(m, n))
    CERASTES_ENSURES(cerastes_owns_range(m, n))
{
  (void)n;
  strcpy(m, "abc");  // <- here x2
}

int main(void)
{
  return 0;
}
