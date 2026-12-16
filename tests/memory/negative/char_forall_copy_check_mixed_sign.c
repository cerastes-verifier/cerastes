// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/char_forall_copy_check.c
// Pins: Audit A's should-fix 1: a signed char range against an unsigned char range, both promoted to int (value-preserving): -1 against 255 differ, so the check of the quantifier fails
// Pre-registered from record 0075 item 1's exception F1 (Part A), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_su(int k, const signed char *a, const unsigned char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

int check_mixed(void)
    CERASTES_ENSURES(r, r == 0)
{
  signed char a[2] = {-1, 1};
  unsigned char b[2] = {255, 1};
  CERASTES_CHECK(cerastes_forall(same_su, a, b, 2));  // <- here
  return a[1] - b[1];
}
