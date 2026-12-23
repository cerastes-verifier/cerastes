// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: `owns(*s)` covers the member; a contract compares it with null and with its old value; the caller still knows it non-null after the call
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

int fire(struct ops *s, int x)
    CERASTES_REQUIRES(cerastes_owns(*s) && s->cb != NULL)
    CERASTES_ENSURES(r, cerastes_owns(*s) && s->cb == cerastes_old(s->cb))
{
  return s->cb(x);
}

int use(int x)
{
  struct ops a = {inc, 0};
  int r = fire(&a, x);
  CERASTES_CHECK(a.cb != NULL);
  return r > 0 && a.cb(x) > 0;
}
