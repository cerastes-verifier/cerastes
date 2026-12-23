// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 6 (C5): the argument's call that writes the callee's cell is made in a statement of its own, then `s.cb(x)`, `s->cb(x)` and a global's call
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

static int (*hook)(int) = inc;

static int reset(void)
    CERASTES_REQUIRES(cerastes_owns(hook))
    CERASTES_ENSURES(r, cerastes_owns(hook) && hook == inc && r == 1)
{
  hook = inc;
  return 1;
}

int main(void)
{
  int a = reset();
  int r = hook(a) > 0;
  struct ops s = {inc, 0};
  s.cb = inc;
  r += s.cb(1) > 0;
  struct ops *t = &s;
  r += t->cb(2) > 0;
  return r > 0;
}
