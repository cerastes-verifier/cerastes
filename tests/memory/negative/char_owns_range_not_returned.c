// expect: error permission @ L16
// mode: c23, c++20
// twin: tests/memory/char_owns_range.c
// Pins: 0060 items 5 and 9: keep's contract takes the range and never gives it back (its ensures drops owns_range(p, n)), so the caller's read of a[0] after the call has no permission
// Pre-registered from record 0075 item 1 (Part A), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>
void keep(signed char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n));

int use(void)
    CERASTES_ENSURES(r, r == 1)
{
  signed char a[4] = {1, 0, 0, 2};
  keep(a, 4);
  return a[0];  // <- here
}
