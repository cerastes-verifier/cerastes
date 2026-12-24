// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 19 (question 831): the address goes through the results of two `static` functions (`pick` returns `where()`) to an automatic pointer of `main`: nothing leaves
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
  CERASTES_CHECK(*q == 3);
  return 0;
}
