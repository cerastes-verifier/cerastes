// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the owner is not escaped, so the declared-only function takes no atom and its result is not the `static` local
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

static int use(int x)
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

int main(void)
{
  return use(1);
}
