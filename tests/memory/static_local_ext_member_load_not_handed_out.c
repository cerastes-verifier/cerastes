// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C): nobody hands `s` out, so an object of its type reached through a member of a result is not `s`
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

struct holder
{
  struct outer* b;
};

struct holder* get_held(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && r->b != NULL && cerastes_owns(*r->b));

int use(int x)
{
  static struct outer s;
  struct holder* h = get_held();
  s.k = x;
  h->b->k = 1;
  CERASTES_CHECK(s.k == x);
  return s.k < 0;
}
