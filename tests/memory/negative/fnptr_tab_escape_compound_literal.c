// expect: error check @ L21
// mode: c23
// twin: tests/memory/fnptr_tab_escape_not_converted.c
// Pins: S4: a function converted only by a compound literal, in a function nobody calls, can be called back
// c-only: C++ has no compound literals (the front end refuses the extension)
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef void (*hook)(void);

void fire(void)
    CERASTES_ENSURES(true);

static void cb(void)
{
  static int n = 0;
  n = 1;
  fire();
  CERASTES_CHECK(n == 1);  // <- here
  if (n > 1)
  {
    n = 0;
  }
}

int unused(void)
{
  hook *p = (hook[2]){NULL, cb};
  return p != NULL;
}

int main(void)
{
  return 0;
}
