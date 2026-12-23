// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R2: `{0}` gives null elements, which a check knows; one is then stored and called
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(int x)
{
  unop t[4] = {0};
  CERASTES_CHECK(t[2] == NULL);
  t[3] = inc;
  return t[3](x) > 0 && t[0] == NULL;
}
