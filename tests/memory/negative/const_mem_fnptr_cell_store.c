// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/const_mem_fnptr_cell.c
// Pins: a store over the `const` callback member behind a cast
// Pre-registered from record 0078 item 10
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*const cb)(int);
  int k;
};

int use(void)
{
  struct ops a = {inc, 0};
  *(int (**)(int))&a.cb = inc;  // <- here
  return a.cb(1) + a.k;
}
