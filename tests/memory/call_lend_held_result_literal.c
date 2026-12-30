// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 3 (F14) in a function that holds a string literal: a result's cell lent together with a global's stays named (two places)
// Pre-registered from record 0086 item 3 (S19, the repair of `unname_gapped_lends`), written after its code (test-mutator-7), before its first run
#include <cerastes.h>
#include <stddef.h>
int n;
int* get(void)
    CERASTES_REQUIRES(cerastes_owns(n))
    CERASTES_ENSURES(cerastes_owns(n))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void put(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(n))
    CERASTES_ENSURES(cerastes_owns(n));
void use(void)
    CERASTES_REQUIRES(cerastes_owns(n))
    CERASTES_ENSURES(cerastes_owns(n))
{
  (void)"x"[0];
  int* p = get();
  *p = 3;
  put(p);
}
