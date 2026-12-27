// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0044 item 6 and 0063 items 13 and 14 (M5b's question 1605): an element of an array member of a braced temporary, `S{{1, 2}, 3}.a[i]`, is its value at a symbolic index, as an initializer and in a `return` (the merged front end builds it; before, it was refused)
// Pre-registered from records 0044 item 6 and 0063 items 13 and 14 before the test's first run: verifies
#include <cerastes.h>

struct S {
  int a[2];
  int n;
};

int pick_initializer(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == i + 1)
{
  int r = S{{1, 2}, 3}.a[i];
  return r;
}

int pick_return(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == i + 1)
{
  return S{{1, 2}, 3}.a[i];
}
