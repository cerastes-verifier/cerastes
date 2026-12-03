// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 5: <, <=, >, >= of two pointers into one object, one of them one past the end: the rows pass and the value is the comparison of the offsets (true and false results)
// Pre-registered from record 0065 item 5, before any run: verifies
#include <cerastes.h>

int lt(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *p = a + 1;
  int *q = a + 2;
  return p < q;
}

int le(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *p = a + 1;
  int *q = a + 2;
  return p <= q;
}

int gt(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *p = a + 1;
  int *q = a + 2;
  return q > p;
}

int ge(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *p = a + 1;
  int *q = a + 2;
  return q >= p;
}

int not_gt(void)
    CERASTES_ENSURES(r, r == 0)
{
  int a[3] = {1, 2, 3};
  int *p = a + 1;
  int *q = a + 2;
  return p > q;
}

int past_order(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *e = a + 3;
  int *l = a + 2;
  return e > l;
}
