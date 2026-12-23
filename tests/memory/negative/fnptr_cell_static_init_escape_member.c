// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_init_escape.c
// Pins: record 0076 item 8 (C3, C4): a function converted by a structure leaf's initializer only is escaped: a declared-only function counts as calling it, so its `static` local is unknown after that call
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void fire(void)
    CERASTES_ENSURES(true);

static int counter(int x)
{
  static int n;
  n = 5;
  fire();
  CERASTES_CHECK(n == 5);  // <- here
  return x + n * 0;
}

struct ops {
  int (*cb)(int);
};

static struct ops table = {counter};

int main(void)
{
  return (counter(1) > 0) + (table.cb != NULL);
}
