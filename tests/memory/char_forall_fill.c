// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0061 items 6 and 9 over the three character types (item 1): a filler that stores a character parameter v in every byte and ensures cerastes_forall(is_v, p, n, v) over the range, a caller that reads one byte after the call
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool is_v_c(int k, const char *p, int n, char v)
{
  return !(0 <= k && k < n) || p[k] == v;
}

void fill_c(char *p, int n, char v)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(is_v_c, p, n, v))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(is_v_c, p, i, v))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = v;
    i++;
  }
}

int caller_c(void)
    CERASTES_ENSURES(r, r == 5)
{
  char a[4] = {0, 0, 0, 0};
  fill_c(a, 4, 5);
  CERASTES_CHECK(a[2] == 5);
  return a[2];
}


CERASTES_PURE bool is_v_s(int k, const signed char *p, int n, signed char v)
{
  return !(0 <= k && k < n) || p[k] == v;
}

void fill_s(signed char *p, int n, signed char v)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(is_v_s, p, n, v))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(is_v_s, p, i, v))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = v;
    i++;
  }
}

int caller_s(void)
    CERASTES_ENSURES(r, r == 5)
{
  signed char a[4] = {0, 0, 0, 0};
  fill_s(a, 4, 5);
  CERASTES_CHECK(a[2] == 5);
  return a[2];
}


CERASTES_PURE bool is_v_u(int k, const unsigned char *p, int n, unsigned char v)
{
  return !(0 <= k && k < n) || p[k] == v;
}

void fill_u(unsigned char *p, int n, unsigned char v)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(is_v_u, p, n, v))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(is_v_u, p, i, v))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = v;
    i++;
  }
}

int caller_u(void)
    CERASTES_ENSURES(r, r == 5)
{
  unsigned char a[4] = {0, 0, 0, 0};
  fill_u(a, 4, 5);
  CERASTES_CHECK(a[2] == 5);
  return a[2];
}
