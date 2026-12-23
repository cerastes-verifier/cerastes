// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8, "Handed-out `static` locals": no function with a body can cover an output atom with `n`, so the declared-only function's result is not `n` and the write through it leaves `n` as it was (the reverse of the first form of the rule: a RULE CHANGE)
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

int use(int x)
{
  static int n = 0;
  int* p = get();
  n = x;
  if (p != NULL)
  {
    *p = 5;
    CERASTES_CHECK(n == x);
  }
  return n < 0;
}
