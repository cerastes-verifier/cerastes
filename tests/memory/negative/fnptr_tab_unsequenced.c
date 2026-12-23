// expect: rejected cerastes-unsequenced_modification @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_sequenced.c
// Pins: R4: `t[i++](i)`: the callee is sequenced as an argument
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

int use(int i)
    CERASTES_REQUIRES(0 <= i && i < 1)
{
  unop t[2] = {inc, dec};
  return t[i++](i) > 0;  // <- here
}
