// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0060 item 11 and 0061 item 9 over the three character types (item 1): a loop that writes p[i] = 7 over an owns_range parameter, the invariant says every byte written so far is 7 (cerastes_forall), the ensures says every byte is 7
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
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
  while (i < n) {
    p[i] = 7;
    i++;
  }
}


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
  while (i < n) {
    p[i] = 7;
    i++;
  }
}


CERASTES_PURE bool is_seven_u(int k, const unsigned char *p, int n)
{
  return !(0 <= k && k < n) || p[k] == 7;
}

void fill_u(unsigned char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(is_seven_u, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(is_seven_u, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 7;
    i++;
  }
}
