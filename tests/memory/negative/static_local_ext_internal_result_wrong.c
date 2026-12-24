// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/static_local_ext_internal_result.c
// Pins: a wrong `check` through the pointer that the internal function returned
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

int main(void)
{
  int* q = where();
  *q = 3;
  int* g = get();
  *g = 5;
  CERASTES_CHECK(*q == 4);  // <- here
  return 0;
}
