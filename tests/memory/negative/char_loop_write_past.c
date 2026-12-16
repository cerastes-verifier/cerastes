// expect: error out-of-bounds @ L22
// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/char_loop_write.c
// Pins: 0060 item 11 (tests/memory/negative/range_loop_fill_high.c): the loop runs to i <= n: p[n] fails its bound row and its write-permission row at the store (two real cases at one line; the failed permission row's assumption ends the path, so nothing is reported for the invariant)
// Pre-registered from record 0075 item 1 (Part A), before any run: out-of-bounds at the marked line and permission at the marked line
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool is_seven_s(int k, const signed char *p, int n)
{
  return !(0 <= k && k < n) || p[k] == 7;
}

void fill_s(signed char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(is_seven_s, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(is_seven_s, p, i))
  CERASTES_DECREASES(n - i)
  while (i <= n) {
    p[i] = 7;  // <- here
    i++;
  }
}
