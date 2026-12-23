// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C), the accepted side: the object reached through a load is a structure, not the handed-out `static int`: a place of another type cannot be the local, although its members have the local's type
#include <cerastes.h>
#include <stddef.h>

struct obj
{
  int k;
  int m;
};

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n;
  return &n;
}

struct obj** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));

int use(void)
{
  struct obj** pp = get();
  (*pp)->k = 1;
  int* q = where();
  *q = 2;
  CERASTES_CHECK((*pp)->k == 1);
  return 0;
}
