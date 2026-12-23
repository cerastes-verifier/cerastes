// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R6: an `ensures` quantifier over cleared elements
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

CERASTES_PURE bool all_null(int i, unop_fn **t, int n)
{
  return !(0 <= i && i < n) || t[i] == NULL;
}

void clear2(unop_fn **t)
    CERASTES_REQUIRES(cerastes_owns_range(t, 2))
    CERASTES_ENSURES(cerastes_owns_range(t, 2) && cerastes_forall(all_null, t, 2))
{
  t[0] = NULL;
  t[1] = NULL;
}
