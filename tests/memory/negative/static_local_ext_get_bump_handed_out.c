// expect: error permission @ L46
// mode: c23, c++20
// twin: tests/memory/static_local_ext_get_bump.c
// Pins: record 0076 item 8: `where` hands its own `m` out, the result of `get` may be `m`, and `bump` takes `m`'s atom beside it
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void log_event(int k)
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

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int m = 0;
  return &m;
}

static void bump(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  if (*p < 100)
  {
    ++*p;
  }
  log_event(*p);
}

void use(void)
{
  int* p = get();
  *p = 3;
  bump(p);  // <- here
}
