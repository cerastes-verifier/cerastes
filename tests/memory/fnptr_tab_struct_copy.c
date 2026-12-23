// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 10: a structure with a table of callbacks is copied when every element has a value and is held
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

struct tab
{
  unop t[2];
};

static void look([[maybe_unused]] unop *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
}

int use(int x)
{
  struct tab a;
  a.t[0] = inc;
  a.t[1] = dec;
  look(&a.t[1]);
  struct tab b = a;
  return b.t[0](x);
}
