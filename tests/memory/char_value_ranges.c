// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0060 items 3 and 4 and 0059 item 3 over the three character types (item 1): an element read of a range parameter is in the type's range (plain char and signed char -128 to 127, unsigned char 0 to 255), and a store of the type's largest (smallest) value verifies
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int get_c(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && -128 <= r && r <= 127 && r == p[0])
{
  (void)n;
  return p[0];
}

int get_s(const signed char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && -128 <= r && r <= 127 && r == p[0])
{
  (void)n;
  return p[0];
}

int get_u(const unsigned char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r && r <= 255 && r == p[0])
{
  (void)n;
  return p[0];
}

void put_c(char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0] == 127)
{
  (void)n;
  p[0] = 127;
}

void put_s(signed char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0] == -128)
{
  (void)n;
  p[0] = -128;
}

void put_u(unsigned char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0] == 255)
{
  (void)n;
  p[0] = 255;
}
