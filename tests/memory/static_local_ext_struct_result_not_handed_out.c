// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C): nobody hands `s` out, so an object a returned structure holds is not its member
#include <cerastes.h>
#include <stddef.h>

struct buf
{
  int n;
  int m;
};

struct outer
{
  struct buf in;
  int k;
};

struct pair
{
  int* p;
  int tag;
};

struct pair get_pair(void)
    CERASTES_ENSURES(r, r.p != NULL && cerastes_owns(*r.p));

int use(int x)
{
  static struct outer s;
  struct pair c = get_pair();
  s.k = x;
  *c.p = 1;
  CERASTES_CHECK(s.k == x);
  return s.k < 0;
}
