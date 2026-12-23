// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R1 R4: an array of `K **`: the cells are stored and called through the table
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

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  unop a = inc;
  unop b = dec;
  unop *t[2] = {&a, &b};
  *t[i] = neg;
  CERASTES_CHECK(*t[i] == neg);
  return (*t[i])(x) > 0 && a(x) > 0 && b(x) > 0;
}
