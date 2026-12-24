// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/static_local_ext_pure_macro.c
// Pins: a wrong `check` beside what `static_local_ext_pure_macro.c` pins
// Written for record 0076 item 8 (questions 834, 835) before the code stood (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int twice(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + x)
{
  return x + x;
}

CERASTES_PREDICATE bool cell(int* p)
{
  return cerastes_owns(*p);
}

int count(void)
    CERASTES_ENSURES(r, r == 3)
{
  static int s;
  s = 3;
  CERASTES_CHECK(twice(2) == 4);
  CERASTES_CHECK(s == 4);  // <- here
  return s;
}
