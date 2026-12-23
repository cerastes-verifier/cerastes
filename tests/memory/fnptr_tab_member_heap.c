// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R1 R4: a table in a `malloc`ed structure, filled, called and freed
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

struct ops
{
  unop tab[2];
};

int use(int x, int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  struct ops *s = (struct ops *)malloc(sizeof(struct ops));
  if (s == NULL)
  {
    return 0;
  }
  s->tab[0] = inc;
  s->tab[1] = dec;
  int r = s->tab[i](x);
  free(s);
  return r > 0;
}
