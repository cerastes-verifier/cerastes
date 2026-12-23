// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_not_handed_out.c
// Pins: record 0076 item 8: `where` hands `n` out (`return &n;` under `owns(*r)`), so the declared-only function's result may be `n` and a write through it may change what `where`'s caller wrote
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n = 0;
  return &n;
}

int use(int x)
{
  int* p = get();
  int* q = where();
  *q = x;
  if (p != NULL)
  {
    *p = 5;
    CERASTES_CHECK(*q == x);  // <- here
  }
  return 0;
}
