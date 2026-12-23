// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: `owns` and `reads` of the one member; a designator as an operand of `==` in an `ensures` (a conversion site of the member's type)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

void install(struct ops *s)
    CERASTES_REQUIRES(cerastes_owns(s->cb))
    CERASTES_ENSURES(cerastes_owns(s->cb) && s->cb == inc)
{
  s->cb = inc;
}

int fire(const struct ops *s, int x)
    CERASTES_REQUIRES(cerastes_reads(s->cb) && s->cb != NULL)
    CERASTES_ENSURES(r, cerastes_reads(s->cb))
{
  return s->cb(x);
}

int use(int x)
{
  struct ops a = {dec, 0};
  install(&a);
  CERASTES_CHECK(a.cb == inc && a.k == 0);
  return fire(&a, x) > 0;
}
