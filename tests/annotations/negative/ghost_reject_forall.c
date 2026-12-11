// expect: rejected cerastes-ghost @ L19
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15 (home M8): a ghost local named inside a `cerastes_forall` (an argument; the quantifier has no consumer for it) is refused at the use
// Pre-registered from the edg-backend's probe a11_forall_use.c (report g-2): one rejection `cerastes-ghost` at the line of the `cerastes_forall` that names the ghost local `g`; the declaration at L18 is legal ghost code and is not reported
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool ge(int k, const int* a, int n, int lo)
{
  return !(0 <= k && k < n) || a[k] >= lo;
}

int f(const int* a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3))
{
  CERASTES_GHOST(int g = 0);
  CERASTES_CHECK(cerastes_forall(ge, a, 3, g));  // <- here
  return a[0];
}
