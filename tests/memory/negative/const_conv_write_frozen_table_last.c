// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/const_conv_fnptr_table.c
// Pins: a write through `(unop *)` into the LAST element of a frozen local table of function pointers
// Pre-registered from record 0078 items 2, 3 and 13 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x;
}

static int dec(int x)
{
  return x;
}

void f(void)
{
  unop const t[2] = {inc, dec};
  unop *q = (unop *)t;
  q[1] = inc;  // <- here
}
