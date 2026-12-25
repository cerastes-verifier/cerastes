// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/const_conv_fnptr_table.c
// Pins: a write through `(unop *)` into a `static const` table of function pointers
// Pre-registered from record 0078 items 2, 3 and 13, before any run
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

static unop const ct[2] = {inc, dec};

void f(void)
{
  unop *q = (unop *)ct;
  q[0] = dec;  // <- here
}
