// expect: rejected cerastes-unsupported_expression @ L13
// mode: c++20
// twin: tests/memory/ptr_arith_addr_of_deref.c
// Pins: 0065 item 2 ("Folded forms", question 477): C++'s front end keeps &*(p + i) as address_of(indirect(padd)), and the encoder rejects the address of anything but a local or a member, as it rejects &*p today ("taking the address of anything but a local variable or a member of a struct"): fail closed, M8; measured with edg-backend's probe (report 6, c++20 only: C folds the form to p + i, whose pins are tests/memory/ptr_arith_addr_of_deref.c and negative/ptr_arith_addr_of_deref_past.c)
// Pre-registered from record 0065 item 2 and the end-to-end probe, before any run on the joined build
#include <cerastes.h>

int addr_of_deref(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[i])
{
  (void)n;
  int *e = &*(p + i);  // <- here
  return *e;
}
