// expect: verified
// expect: native-ok
// c-only: `register` is not a storage class in C++17 and later
// Pins: 0076 item 8, question 836: what stays accepted beside the refusals: a `register` local without an asm label, and names
// that are not reserved for the compiler with a symbol of their own (`_x` at file scope, `x__y`, and the local `__z`, which
// has no linkage).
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
  CERASTES_CHECK(_x == 3);
  return 0;
}
