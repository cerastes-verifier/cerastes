// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 19 (question 831): a `static` function returns the address of its own `static` local and only `main` calls it, beside a declared-only function with an output: the result is followed to its call, where it stays in an automatic pointer, so nothing leaves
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
  CERASTES_CHECK(*q == 3);
  return 0;
}
