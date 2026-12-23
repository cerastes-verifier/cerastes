// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: C9.8: a single heap cell of a function pointer, allocated, written, called through and freed
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int zero(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x * 0;
}

int use(void)
{
  first_fn **p = (first_fn **)malloc(sizeof *p);
  if (p == NULL) {
    return 0;
  }
  *p = zero;
  int r = (*p)(1);
  CERASTES_CHECK(r >= 0);
  free(p);
  return r >= 0;
}
