// expect: error null-dereference @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_fence_array_of_struct.c
// Pins: R12: a null callback of the array called
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

int use(void)
{
  struct ops t[2] = {{inc, 0}, {NULL, 1}};
  int a = t[0].cb(0);
  return t[1].cb(a);  // <- here
}
