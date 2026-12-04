// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23, c++20
// twin: tests/memory/pure_check_local_array.c
// Pins: 0065 item 7 (last bullet; retired by Part C): p + 1 as the pointer argument of a pure function's application in a check is refused although pick does not read through it (until Part C lifts it, p + c stays refused as the pointer argument of a pure application, in code as in annotations); the frozen binary gives unsupported_expression at it in both modes (the tag of forall_reject_base_arithmetic.c); a pure function's CALL in code is spec_call_in_code, a front-end error, so the application is written in a check
// Pre-registered from record 0065 item 7, edg-backend's report 6 (the shapes pin's use_pure) and a frozen-binary measurement (build/m4.5e2/s6/q4_pure.c), before any run on the joined build: rejected
#include <cerastes.h>

CERASTES_PURE int pick(const int *a, int i)
{
  return i;
}

int use_pure(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  CERASTES_CHECK(0 == 1); /*W*/
  CERASTES_CHECK(pick(p + 1, 0) == 0);  // <- here
  return 0;
}
