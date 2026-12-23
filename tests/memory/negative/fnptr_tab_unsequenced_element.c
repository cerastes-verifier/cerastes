// expect: error unsequenced @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_sequenced_element.c
// Pins: R4: the callee is read as an argument is: C does not order it with the call that changes the element
// Pre-registered from record 0076 items 10 and 11 against snapshot p1's first results (M4.7 session 5): an outcome is a prediction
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

static int step(unop *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t) && *t != NULL)
{
  *t = dec;
  return 1;
}

int use(void)
{
  unop t[2] = {inc, dec};
  return t[0](step(&t[0])) > 0;  // <- here
}
