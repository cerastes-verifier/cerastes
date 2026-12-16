// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0060 items 3, 4, 5 and 9 over the three character types (item 1): cerastes_reads_range(p, n) of a const pointer to each type, the first and the last element read, the range given back, a caller that lends a local array
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int first_last_c(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int use_c(void)
    CERASTES_ENSURES(r, r == 5)
{
  char a[3] = {1, 2, 4};
  return first_last_c(a, 3);
}


int first_last_s(const signed char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int use_s(void)
    CERASTES_ENSURES(r, r == 5)
{
  signed char a[3] = {1, 2, 4};
  return first_last_s(a, 3);
}


int first_last_u(const unsigned char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int use_u(void)
    CERASTES_ENSURES(r, r == 5)
{
  unsigned char a[3] = {1, 2, 4};
  return first_last_u(a, 3);
}
