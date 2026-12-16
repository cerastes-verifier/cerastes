// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/memory/char_loop_write.c
// Pins: 0061 item 9: the loop stops at n - 1, so the last byte is not written and the quantified ensures over n bytes does not follow from the invariant
// Pre-registered from record 0075 item 1 (Part A), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool is_seven_c(int k, const char *p, int n)
{
  return !(0 <= k && k < n) || p[k] == 7;
}

void fill_c(char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(is_seven_c, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(is_seven_c, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n - 1) {
    p[i] = 7;
    i++;
  }
}  // <- here
