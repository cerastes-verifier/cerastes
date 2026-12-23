// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R8 D1 advisor (f): a matrix passed to a declared-only function that is granted none of it: no cycle
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

void fire(unop_fn *t[][2], int n)
    CERASTES_REQUIRES(n >= 0);

static int handler(int x)
{
  unop_fn *m[1][2] = {{NULL, NULL}};
  fire(m, 1);
  return x;
}

int use(void)
{
  unop_fn *h[1] = {handler};
  return h[0] != NULL;
}
