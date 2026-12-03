// expect: error out-of-bounds @ L13
// mode: c23, c++20
// twin: tests/memory/ptr_arith_add_param.c
// Pins: 0065 item 2: p + i with i == n + 1 on a parameter that owns n elements is more than one past the end: out-of-bounds (the range's shape gives off + n <= len only)
// Pre-registered from record 0065 item 2, before any run
#include <cerastes.h>

int past_param(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n && 0 <= i && i <= n + 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  (void)n;
  [[maybe_unused]] int *e = p + i;  // <- here
  return 0;
}
