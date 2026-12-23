// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: S3: an initialization marker on a table of function pointers, as on a table of enumerations: a `ref_to_uninit` parameter takes a table with no value; the caller reads nothing back
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int zero(int x)
{
  (void)x;
  return 0;
}

static void fill(CERASTES_REF_TO_UNINIT unop *t)
    CERASTES_REQUIRES(cerastes_owns_range(t, 2))
    CERASTES_ENSURES(cerastes_owns_range(t, 2))
{
  t[0] = zero;
  t[1] = zero;
}

int main(void)
{
  unop t[2];
  fill(t);
  return 0;
}
