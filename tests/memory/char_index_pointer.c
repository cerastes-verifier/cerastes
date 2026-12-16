// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0060 items 3 to 5 over the three character types (item 1): p[i] with an int index under 0 <= i < n, read over a reads_range and written over an owns_range, the element named in the ensures
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int get_c(const char *p, int n, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[i])
{
  (void)n;
  return p[i];
}

void set_c(char *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[i] == 5)
{
  (void)n;
  p[i] = 5;
}


int get_s(const signed char *p, int n, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[i])
{
  (void)n;
  return p[i];
}

void set_s(signed char *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[i] == 5)
{
  (void)n;
  p[i] = 5;
}


int get_u(const unsigned char *p, int n, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[i])
{
  (void)n;
  return p[i];
}

void set_u(unsigned char *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[i] == 5)
{
  (void)n;
  p[i] = 5;
}
