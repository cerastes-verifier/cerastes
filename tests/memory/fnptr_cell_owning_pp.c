// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: C9.6: `owning` on a `K **` is accepted where an `enum e **` is: it owns the pointer cell
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int zero(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x * 0;
}

void clear(CERASTES_OWNING first_fn **pp)
{
  if (pp != NULL) {
    *pp = NULL;
  }
}

int use(void)
    CERASTES_ENSURES(r, r == 1)
{
  first_fn *p = zero;
  clear(&p);
  clear(NULL);
  return 1;
}
