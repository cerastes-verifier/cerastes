// expect: rejected cerastes-unsupported_annotation @ L10
// mode: c23, c++20
// twin: tests/memory/range_get_set.c
// Pins: 0065 item 8 (staging pin, retired by Part C): owns_range(p + 1, 2), a range based at an offset, is rejected today as "something other than a pointer parameter"
// Pre-registered from record 0065 item 8 (staged at Step 0 from R2's probe)
#include <cerastes.h>
#include <stddef.h>

int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2))  // <- here
{
  CERASTES_CHECK(0 == 1); /*W*/
  (void)p;
  return 0;
}
