// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a member of a `malloc`'d structure, written then called; the block is freed (the cell brings no block of its own)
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

int use(int x)
{
  struct ops *s = (struct ops *)malloc(sizeof(struct ops));
  if (s == NULL) {
    return 0;
  }
  s->cb = inc;
  s->k = x;
  int r = s->cb(s->k);
  free(s);
  return r > 0;
}
