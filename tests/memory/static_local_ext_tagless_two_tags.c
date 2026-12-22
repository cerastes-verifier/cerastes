// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C), question 736: two structures of different tags stay two types, members alike
#include <cerastes.h>
#include <stddef.h>

struct P
{
  int v;
};

struct Q
{
  int v;
};

struct Q* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct P* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct P s;
  return &s;
}

int use(void)
{
  struct Q* a = get();
  a->v = 1;
  struct P* q = where();
  q->v = 0;
  CERASTES_CHECK(a->v == 1);
  return 0;
}
