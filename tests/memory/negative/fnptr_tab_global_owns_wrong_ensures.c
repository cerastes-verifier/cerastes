// expect: error postcondition @ L30
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_global_owns.c
// Pins: R1: `install` promises the wrong function at an index
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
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

static unop ops[2];

static void install(void)
    CERASTES_REQUIRES(cerastes_owns(ops))
    CERASTES_ENSURES(cerastes_owns(ops) && ops[0] == inc && ops[1] == inc)
{
  ops[0] = inc;
  ops[1] = dec;
}  // <- here

static int fire(int i, int x)
    CERASTES_REQUIRES(cerastes_reads(ops) && 0 <= i && i < 2 && ops[i] != NULL)
    CERASTES_ENSURES(cerastes_reads(ops))
{
  return ops[i](x);
}

int main(void)
{
  install();
  return fire(1, 1) == 7;
}
