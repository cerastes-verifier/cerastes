// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0047 item 5, 0006 item 6 (question 747): `owning` on a function is a contract, `ensures(r == NULL || owns_block(r))`: a function with no body that has only the mark is called; the caller tests the result, writes it and frees it
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING int *make(void);

void f(void)
{
  CERASTES_OWNING int *p = make();
  if (p != NULL) {
    *p = 1;
    free(p);
  }
}
