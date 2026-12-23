// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C): nobody hands `s` out, so a structure of the type of its member is not part of it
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

struct buf* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int use(int x)
{
  static struct outer s;
  struct buf* a = get();
  s.in.n = x;
  a->n = 1;
  CERASTES_CHECK(s.in.n == x);
  return s.in.n < 0;
}
