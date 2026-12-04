// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/range_get_set.c
// Pins: 0065 item 7 (staging pin, retired by Part C): p + 1 in a contract is rejected today with the pointer-arithmetic text
// Pre-registered from record 0065 item 7 (staged at Step 0 from R2's probe)
#include <cerastes.h>
#include <stddef.h>

int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && p + 1 != p)  // <- here
{
  CERASTES_CHECK(0 == 1); /*W*/
  (void)p;
  return 0;
}
