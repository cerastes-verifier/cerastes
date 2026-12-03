// expect: error out-of-bounds @ L14
// mode: c23
// c-only: C folds &*(p + i) to p + i; C++ keeps &*e and the encoder rejects it there (negative/ptr_arith_reject_addr_of_deref.cpp)
// twin: tests/memory/ptr_arith_addr_of_deref.c
// Pins: 0065 item 2 ("Folded forms"): &*(p + i) in C with i == n + 1 on a parameter that owns n elements is more than one past the end: out-of-bounds, as p + i is (C only: C++ rejects &*e, tests/memory/negative/ptr_arith_reject_addr_of_deref.cpp)
// Pre-registered from record 0065 item 2, before any run on the joined build
#include <cerastes.h>

int addr_of_deref_past_end(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n && 0 <= i && i - 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  (void)n;
  [[maybe_unused]] int *e = &*(p + i);  // <- here
  return 0;
}
