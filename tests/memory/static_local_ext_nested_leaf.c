// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C), the accepted side: every `int` sub-object of `s` is a scalar leaf, one of them in a nested structure, so the cover lists them all and the program is accepted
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

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct outer* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct outer s;
  return &s;
}

int use(void)
{
  int* a = get();
  *a = 1;
  struct outer* q = where();
  q->in.n = 2;
  CERASTES_CHECK(q->in.n == 2);
  return 0;
}
