// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R8: a declared-only function whose contract grants no part of the table cannot call into it: no cycle
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

void fire(unop_fn **t, int n)
    CERASTES_REQUIRES(n >= 0);

static int handler(int x)
{
  unop_fn *t[1] = {NULL};
  fire(t, 1);
  return x;
}

int use(void)
{
  unop_fn *h[1] = {handler};
  return h[0] != NULL;
}
