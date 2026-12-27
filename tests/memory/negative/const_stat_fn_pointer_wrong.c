// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/const_stat_fn_pointer.c
// Pins: a read through `&hook` gives `inc`: a claim of `dec` fails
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
  unop const *pf = &hook;
  CERASTES_CHECK(*pf == dec);  // <- here
  int v = (*pf)(dec(1));
  return v - v;
}
