// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C): nobody hands `s` out, so the object reached through the result of the declared-only function is not `s`
#include <cerastes.h>
#include <stddef.h>

struct obj
{
  int k;
  int m;
};

struct obj** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));

int use(int x)
{
  static struct obj s;
  struct obj** pp = get();
  s.k = x;
  (*pp)->k = 1;
  CERASTES_CHECK(s.k == x);
  return s.k < 0;
}
