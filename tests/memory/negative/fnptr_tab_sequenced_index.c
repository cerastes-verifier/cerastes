// expect: error out-of-bounds @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_sequenced.c
// Pins: R4: the index taken before the increment reaches the table's length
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

int use(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
{
  unop t[2] = {inc, dec};
  int j = i++;
  return t[j](i) > 0;  // <- here
}
