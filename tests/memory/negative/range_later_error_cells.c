// expect: error permission @ L22
// expect: error division-by-zero @ L23
// mode: c23, c++20
// twin: tests/memory/range_call_local.c
// Pins: record 0081 item 4 (question 1918): an owned range of cells keeps the order shape row then marked rows, and Silicon goes on after a failed shape row, so a call that may pass more than the array holds and a later division by zero are both reported. Over structures the second is hidden (range_struct_later_error_hidden.c)
// Pre-registered from record 0081 item 4, before its first run
#include <cerastes.h>
#include <stddef.h>

void touch(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)p;
  (void)n;
}

int two_mistakes(int n, int z)
    CERASTES_REQUIRES(0 <= n)
{
  int v[2] = {1, 2};
  touch(v, n);   // <- here: n may be 3
  return 1 / z;  // <- second: z may be 0
}
