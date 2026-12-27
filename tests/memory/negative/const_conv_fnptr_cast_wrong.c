// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/const_conv_fnptr_cast.c
// Pins: a write through `(unop *)` into a `static const` table of function pointers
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

static unop const table[2] = {inc, dec};

int of_table(void)
{
  unop *q = (unop *)table;
  q[0] = dec;  // <- here
  return q != NULL;
}

int of_parameter(unop const *t)
    CERASTES_REQUIRES(t == NULL || cerastes_live(t))
{
  unop *q = (unop *)t;
  return q != NULL;
}

int main(void)
{
  return of_table();
}
