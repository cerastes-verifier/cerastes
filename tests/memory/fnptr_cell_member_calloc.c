// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: `calloc` zeroes the member to null (the platform assumption of record 0047 item 2 for function pointers): a check of it, a guarded call, then a written member called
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
  struct ops *s = (struct ops *)calloc(1, sizeof(struct ops));
  if (s == NULL) {
    return 0;
  }
  CERASTES_CHECK(s->cb == NULL);
  if (s->cb != NULL) {
    s->k = s->cb(x);
  }
  s->cb = inc;
  int r = s->cb(x) > 0;
  r += s->k == 0;
  free(s);
  return r > 0;
}
