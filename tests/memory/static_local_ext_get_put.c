// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: beside a counter nobody hands out, the result of a declared-only function is passed with ownership to another, which gives it back (the first form of the rule reported a `permission` error here: a RULE CHANGE against Audit X's observation)
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void put(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

int counter(void)
{
  static int n = 0;
  if (n < 100)
  {
    ++n;
  }
  return n;
}

void use(void)
{
  int* p = get();
  *p = 3;
  put(p);
}
