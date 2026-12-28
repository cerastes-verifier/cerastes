// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/const_stat_fn_pointer.c
// Pins: a store through `(unop *)&hook` into the `const` function pointer
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static unop const hook = inc;

int main(void)
{
  unop *w = (unop *)&hook;
  *w = dec;  // <- here
  return 0;
}
