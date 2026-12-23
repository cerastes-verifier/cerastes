// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R7: a `const` table with a hole, tested before the call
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

static unop const table[3] = {inc, NULL, dec};

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 3)
{
  CERASTES_CHECK(table[1] == NULL);
  if (table[i] != NULL)
  {
    return table[i](x);
  }
  return x;
}
