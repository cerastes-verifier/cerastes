// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/static_local_ext_cover_result.c
// Pins: record 0076 item 8: a wrong value read back through the possibly covered result is reported
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

int use(int x)
{
  static int n = 0;
  n = x;
  int* p = get();
  if (p != NULL)
  {
    *p = 1;
    CERASTES_CHECK(*p == 2);  // <- here
  }
  return n < 0;
}
