// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R1 R3 R4: a table that is a member of an automatic structure: filled by a list, stored and called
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

static int neg(int x)
{
  return x > INT_MIN ? -x : x;
}

struct ops
{
  unop tab[3];
  int n;
};

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 3)
{
  struct ops s = {{inc, dec, neg}, 3};
  s.tab[0] = dec;
  CERASTES_CHECK(s.tab[0] == dec && s.tab[2] == neg);
  return s.tab[i](x) > 0;
}
