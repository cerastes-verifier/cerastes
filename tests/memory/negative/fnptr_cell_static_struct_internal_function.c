// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_struct_main.c
// Pins: record 0041 item 3: the same in a `static` function, which may be entered again: the local is unknown at its entry too (as an integer `static` local is)
#include <cerastes.h>
#include <stddef.h>
#include <limits.h>

typedef int step_fn(int x);

struct ops {
  step_fn *cb;
  int k;
};

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int f(int x)
{
  static struct ops s = {inc, 0};
  CERASTES_CHECK(s.cb == inc);  // <- here
  return s.cb != NULL;
}

int use(int x)
{
  return f(x);
}
