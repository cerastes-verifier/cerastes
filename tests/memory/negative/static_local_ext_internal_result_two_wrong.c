// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/static_local_ext_internal_result_two.c
// Pins: a wrong `check` through the pointer that two internal functions returned
// Written for record 0076 item 19 after Part S2's code (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

static int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s;
  return &s;
}

static int* pick(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  return where();
}

int main(void)
{
  int* q = pick();
  *q = 3;
  int* g = get();
  *g = 5;
  CERASTES_CHECK(*q == 4);  // <- here
  return 0;
}
