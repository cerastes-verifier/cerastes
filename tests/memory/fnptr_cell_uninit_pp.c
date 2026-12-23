// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: C9.6: `ref_to_uninit` on a `K **` out-parameter: the callee writes the cell before it reads it, and the caller passes an uninitialized local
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

static int fill(first_fn **pp CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(r, cerastes_owns(*pp) && r == 1)
{
  *pp = zero;
  return *pp != NULL;
}

int use(void)
    CERASTES_ENSURES(r, r == 1)
{
  first_fn *p;
  return fill(&p);
}
