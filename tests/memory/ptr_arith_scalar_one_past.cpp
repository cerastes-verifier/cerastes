// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0065 item 2 (audit A2, finding 3: invariant 2 for the widening on a scalar base; C++ only, as the auditor's probes w12 and w13): &g + 1 on an int (a pointer one past the object, folded to an address constant) stepped back to read g; the wrong twin is tests/memory/negative/ptr_arith_scalar_one_past_wrong.cpp
// Pre-registered from record 0065 item 2 and the auditor's probe w12 (its read through the one-past pointer, here stepped back), before any run on the recomposed joined build: verifies
#include <cerastes.h>

int g;

int read_back(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == g)
{
  int *e = &g + 1;
  return *(e - 1);
}
