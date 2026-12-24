// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/static_local_ext_uncalled_output.c
// Pins: a wrong `check` beside what `static_local_ext_uncalled_output.c` pins
// Written for record 0076 item 19 (question 828) before the code stood (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

struct S
{
  int v;
};

int* lonely(struct S* q)
    CERASTES_REQUIRES(q != NULL && cerastes_owns(*q))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int* where(void)
{
  static int s;
  s = 3;
  CERASTES_CHECK(s == 4);  // <- here
  return &s;
}
