// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0060 items 3, 4, 5 and 9 over the three character types (item 1): cerastes_owns_range(p, n) of each type, the first and the last element written, the range given back, and the stored values known to the caller after the call
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
void set_ends_c(char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0] == 1 && p[n - 1] == 2)
{
  p[0] = 1;
  p[n - 1] = 2;
}

int use_c(void)
    CERASTES_ENSURES(r, r == 3)
{
  char a[4] = {0, 0, 0, 0};
  set_ends_c(a, 4);
  return a[0] + a[3];
}


void set_ends_s(signed char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0] == 1 && p[n - 1] == 2)
{
  p[0] = 1;
  p[n - 1] = 2;
}

int use_s(void)
    CERASTES_ENSURES(r, r == 3)
{
  signed char a[4] = {0, 0, 0, 0};
  set_ends_s(a, 4);
  return a[0] + a[3];
}


void set_ends_u(unsigned char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0] == 1 && p[n - 1] == 2)
{
  p[0] = 1;
  p[n - 1] = 2;
}

int use_u(void)
    CERASTES_ENSURES(r, r == 3)
{
  unsigned char a[4] = {0, 0, 0, 0};
  set_ends_u(a, 4);
  return a[0] + a[3];
}
