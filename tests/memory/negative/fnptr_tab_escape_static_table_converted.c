// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_escape_static_table.c
// Pins: R8: converted only by a mutable static table, the owner is escaped: the declared-only function may call it
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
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

static hook hooks[1] = {cb};

int main(void)
{
  hooks[0]();
  return 0;
}
