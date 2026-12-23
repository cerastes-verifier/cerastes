// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_escape_not_converted.c
// Pins: S4: a function converted only by an automatic table, in a function nobody calls, can be called back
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
  hook t[2] = {cb, NULL};
  return t[1] == NULL;
}

int main(void)
{
  return 0;
}
