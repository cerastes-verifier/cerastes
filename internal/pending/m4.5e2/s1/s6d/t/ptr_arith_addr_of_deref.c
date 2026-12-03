// expect: verified
// expect: native-ok
// mode: c23
// c-only: C folds &*(p + i) to p + i; C++ keeps &*e and the encoder rejects it there (negative/ptr_arith_reject_addr_of_deref.cpp)
// Pins: 0065 item 2 ("Folded forms"): &*(p + i) in C, which the front end folds to p + i (C++ keeps &*e and the encoder rejects it there as it rejects &*p, tests/memory/negative/ptr_arith_reject_addr_of_deref.cpp): the same rows as p + i, and the value is the element's address; C only
// Pre-registered from record 0065 item 2 and edg-backend's probe (report 6: c23 verifies it, c++20 rejects it), before any run on the joined build: verifies
#include <cerastes.h>

int addr_of_deref(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[i])
{
  (void)n;
  int *e = &*(p + i);
  return *e;
}
