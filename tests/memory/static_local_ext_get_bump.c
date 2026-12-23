// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the same through a function of this unit that calls a declared-only function, and so carries the counter's atom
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
  bump(p);
}
