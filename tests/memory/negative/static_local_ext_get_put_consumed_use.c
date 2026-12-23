// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/static_local_ext_get_put_consumed.c
// Pins: record 0076 item 8: the object given for good is not written after
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void put(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(true);

int counter(void)
{
  static int n = 0;
  if (n < 100)
  {
    ++n;
  }
  return n;
}

void use(void)
{
  int* p = get();
  *p = 3;
  put(p);
  *p = 4;  // <- here
}
