// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 1's exception (F1; question 261): the same two-class quantifier over two local character arrays in a check
// Pre-registered from record 0075 item 1's exception F1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_at_c(int k, const char *a, const char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

int check_c(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[4] = {1, 2, 3, 4};
  char b[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(same_at_c, a, b, 4));
  return a[0] - b[0];
}


CERASTES_PURE bool same_at_s(int k, const signed char *a, const signed char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

int check_s(void)
    CERASTES_ENSURES(r, r == 0)
{
  signed char a[4] = {1, 2, 3, 4};
  signed char b[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(same_at_s, a, b, 4));
  return a[0] - b[0];
}


CERASTES_PURE bool same_at_u(int k, const unsigned char *a, const unsigned char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

int check_u(void)
    CERASTES_ENSURES(r, r == 0)
{
  unsigned char a[4] = {1, 2, 3, 4};
  unsigned char b[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(same_at_u, a, b, 4));
  return a[0] - b[0];
}
