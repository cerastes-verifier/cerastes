// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R4: `s->tab[i](x)` behind a test, the structure read through a pointer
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

int call(const struct ops *s, int i, int x)
    CERASTES_REQUIRES(cerastes_reads(*s) && 0 <= i && i < 3)
    CERASTES_ENSURES(cerastes_reads(*s))
{
  if (s->tab[i] != NULL)
  {
    return s->tab[i](x);
  }
  return x;
}

int main(void)
{
  struct ops s = {{inc, dec, neg}, 3};
  return call(&s, 1, 5) == 4;
}
