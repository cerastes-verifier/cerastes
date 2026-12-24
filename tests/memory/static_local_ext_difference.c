// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `p - buf` lets nothing out: a difference cannot carry an address, so a `static` array beside a declared-only function with an output is accepted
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
  CERASTES_CHECK(d == 2);
  return (int)d;
}
