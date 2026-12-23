// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C), the accepted side: an object of another type reached through a load beside a handed-out local: nothing of it can be the local, so the program is accepted
#include <cerastes.h>
#include <stddef.h>

struct obj
{
  int k;
  int m;
};

struct other
{
  long v;
};

struct other** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));

struct obj* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct obj s;
  return &s;
}

int use(void)
{
  struct other** pp = get();
  (*pp)->v = 1;
  struct obj* q = where();
  q->k = 2;
  CERASTES_CHECK((*pp)->v == 1);
  return 0;
}
