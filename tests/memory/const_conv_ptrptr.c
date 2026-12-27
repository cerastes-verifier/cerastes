// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: an `int *const *` to `int **` conversion over a mutable pointer cell, which is written through the result
// Pre-registered from record 0078 item 3 (Part C), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

int use(void)
    CERASTES_ENSURES(r, r == 2)
{
  int x = 1;
  int y = 2;
  int *p = &x;
  int *const *cpp = &p;
  int **pp = (int **)cpp;
  *pp = &y;
  return *p;
}
