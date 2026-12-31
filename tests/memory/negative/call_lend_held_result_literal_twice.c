// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/call_lend_held_result_literal.c
// Pins: the twin: the callee does not give the result's cell back, so a second call cannot take it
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
  put(p);
}
