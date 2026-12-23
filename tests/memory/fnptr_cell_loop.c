// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 with record 0038: a member callback called in a loop, the invariant carrying the atom and the null fact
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

static int apply_n(struct ops *s, int n)
    CERASTES_REQUIRES(cerastes_owns(*s) && s->cb != NULL && 0 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns(*s))
{
  int acc = 0;
  CERASTES_INVARIANT(cerastes_owns(*s) && s->cb != NULL && 0 <= n && n <= 100)
  CERASTES_DECREASES(n)
  while (n > 0) {
    acc = s->cb(acc);
    n -= 1;
  }
  return acc;
}

int use(void)
{
  struct ops s = {inc, 0};
  int r = apply_n(&s, 3);
  return r * 0 + s.k;
}
