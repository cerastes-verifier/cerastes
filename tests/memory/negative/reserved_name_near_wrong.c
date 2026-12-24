// expect: error check @ L19
// c-only: `register` is not a storage class in C++17 and later
// twin: tests/memory/reserved_name_near.c
// Pins: 0076 item 8, question 836: the twin of reserved_name_near.c: the names that stay accepted are still verified.
#include <cerastes.h>

int _x = 0;
static int x__y(int v)
    CERASTES_ENSURES(r, r == v)
{
  return v;
}

int main(void)
{
  register int a = 1;
  int __z = x__y(2);
  _x = a + __z;
  CERASTES_CHECK(_x == 4);  // <- here
  return 0;
}
