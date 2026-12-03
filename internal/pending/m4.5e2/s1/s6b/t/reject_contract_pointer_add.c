// expect: rejected cerastes-unsupported_expression @ L11
// expect: rejected cerastes-unsupported_expression @ L26
// mode: c23, c++20
// twin: tests/memory/range_get_set.c
// Pins: 0065 item 7 (staging pin, retired by Part C): p + 1 in a contract is rejected today with the pointer-arithmetic text; and p + 1 as the pointer argument of a pure function's application in a check is refused although pick does not read through it (item 7's last bullet: until Part C lifts it, p + c stays refused as the pointer argument of a pure application, in code as in annotations; the frozen binary gives unsupported_expression at it, the tag of forall_reject_base_arithmetic.c; moved here from ptr_arith_reject_shapes.c, where a pure function's call in code is spec_call_in_code, a front-end error that stops the file)
// Pre-registered from record 0065 item 7 (staged at Step 0 from R2's probe; the second row added in report 6 from the end-to-end probe and a frozen-binary measurement)
#include <cerastes.h>
#include <stddef.h>

int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && p + 1 != p)  // <- here
{
  (void)p;
  return 0;
}

CERASTES_PURE int pick(const int *a, int i)
{
  return i;
}

int use_pure(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  CERASTES_CHECK(pick(p + 1, 0) == 0);  // <- here
  return 0;
}
