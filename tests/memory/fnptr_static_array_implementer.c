// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 5, 7: the owner of a `static` local array is the implementer: the dispatcher carries the array and its proof goes through
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int counter(int i)
{
  static int a[2] = {0, 0};
  a[0] = i;
  CERASTES_CHECK(a[0] == i);
  return a[0];
}

int use(int x)
{
  int (*p)(int) = counter;
  return p(x);
}
