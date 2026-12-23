// expect: error uninitialized @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_auto_filled.c
// Pins: R2: an element read before its write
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

int use(void)
{
  unop t[2];
  t[0] = inc;
  t[0] = dec;
  unop p = t[1];  // <- here
  return p != NULL;
}
