// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/static_local_ext_get_put.c
// Pins: record 0076 item 8: with the wrapper the counter is handed out, so the result may be the counter, which the declared-only `put` takes beside it
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void put(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

int counter(void)
{
  static int n = 0;
  if (n < 100)
  {
    ++n;
  }
  return n;
}

int* wrap(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  return get();
}

void use(void)
{
  int* p = get();
  *p = 3;
  put(p);  // <- here
}
