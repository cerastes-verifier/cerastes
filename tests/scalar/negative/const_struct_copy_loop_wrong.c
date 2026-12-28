// expect: error invariant-preserved @ L14
// mode: c23, c++20
// twin: tests/scalar/const_struct_copy_negative_member.c
// Pins: record 0084 C1 (e): a copy in a loop's block is read, so an invariant that wants -6 a turn where the list holds -7 is not preserved
#include <cerastes.h>

struct S { int x; int y; };

int of_a_loop(void)
    CERASTES_ENSURES(r, r == -12)
{
  int total = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && total == -6 * i)  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2)
  {
    const struct S u = {-7, 1};
    struct S t = u;
    total += t.x;
    ++i;
  }
  return total;
}
