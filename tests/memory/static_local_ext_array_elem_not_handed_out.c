// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C): nobody hands `s` out, so an `int` result is no element of its array member
#include <cerastes.h>
#include <stddef.h>

struct wrap
{
  int arr[4];
};

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int use(int x)
{
  static struct wrap s;
  int* a = get();
  s.arr[1] = x;
  *a = 1;
  CERASTES_CHECK(s.arr[1] == x);
  return s.arr[1] < 0;
}
