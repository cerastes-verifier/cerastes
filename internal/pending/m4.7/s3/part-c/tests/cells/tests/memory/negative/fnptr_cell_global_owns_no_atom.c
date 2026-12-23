// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_owns.c
// Pins: record 0076 item 9: a function that reads a global without `owns` or `reads` of it: `permission` at the read
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int (*hook)(int) = inc;

static int fire(int x)
{
  int (*p)(int) = hook;  // <- here
  return p != NULL ? p(x) : x;
}

int main(void)
{
  return fire(1);
}
