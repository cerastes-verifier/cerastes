// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the program declares `lonely`, which has an output and no body, and nothing calls it: no function of another file can give `s` back through it, so the address may leave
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
  CERASTES_CHECK(s == 3);
  return &s;
}
