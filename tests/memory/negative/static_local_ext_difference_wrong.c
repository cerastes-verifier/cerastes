// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_difference.c
// Pins: a wrong `check` beside what `static_local_ext_difference.c` pins
// Written for record 0076 item 19 (question 828) before the code stood (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int where(void)
{
  static int buf[4];
  int* g = get();
  int* p = buf;
  p = p + 2;
  ptrdiff_t d = p - buf;
  *g = 5;
  CERASTES_CHECK(d == 3);  // <- here
  return (int)d;
}
