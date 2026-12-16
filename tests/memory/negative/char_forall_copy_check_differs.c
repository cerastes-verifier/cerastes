// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/char_forall_copy_check.c
// Pins: 0075 item 1's exception: the two arrays differ at index 2, so the two-class quantifier of the check does not hold
// Pre-registered from record 0075 item 1's exception F1 (Part A), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_at_u(int k, const unsigned char *a, const unsigned char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

int check_u(void)
    CERASTES_ENSURES(r, r == 0)
{
  unsigned char a[4] = {1, 2, 3, 4};
  unsigned char b[4] = {1, 2, 9, 4};
  CERASTES_CHECK(cerastes_forall(same_at_u, a, b, 4));  // <- here
  return a[0] - b[0];
}
