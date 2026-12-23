// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: the address of a member, `&a.cb` and `&s->cb`, passed to a `K **` parameter that writes the cell
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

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

static void install(int (**pp)(int))
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == inc)
{
  *pp = inc;
}

int use(int x)
{
  struct ops a = {dec, 0};
  install(&a.cb);
  struct ops *s = (struct ops *)malloc(sizeof(struct ops));
  if (s == NULL) {
    return a.cb(x) > 0;
  }
  s->cb = dec;
  s->k = 0;
  install(&s->cb);
  CERASTES_CHECK(s->cb == inc && a.cb == inc);
  int r = s->cb(x) > 0;
  free(s);
  return r + a.k;
}
