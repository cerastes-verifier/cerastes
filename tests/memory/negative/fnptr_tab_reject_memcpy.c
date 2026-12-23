// expect: rejected cerastes-byte_range @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_range_owns.c
// Pins: R10: a byte copy of a table
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <string.h>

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
  unop a[2] = {inc, dec};
  unop b[2];
  memcpy(b, a, sizeof b);  // <- here
  return b[0] != NULL;
}
