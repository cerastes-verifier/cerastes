// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a maker returns a block with a non-null member (the structure result brings no block for the member); it is called and freed
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

static struct ops *make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
    CERASTES_ENSURES(r, r == NULL || r->cb != NULL)
{
  struct ops *s = (struct ops *)malloc(sizeof(struct ops));
  if (s != NULL) {
    s->cb = inc;
    s->k = 0;
  }
  return s;
}

int use(int x)
{
  struct ops *s = make();
  if (s == NULL) {
    return 0;
  }
  int r = s->cb(x);
  free(s);
  return r > 0;
}
