// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 2 and 3 over the three character types (item 1): p + i, *(p + i), &p[i] held in a pointer local and a walking q = p + 1 over a character range, the one-past address p + n formed and not read, *(q - 1), a store through *(p + 1)
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int third_c(char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[2])
{
  (void)n;
  return *(p + 2);
}

int at_c(char *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[i])
{
  (void)n;
  return *(p + i);
}

int addr_c(char *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[i])
{
  (void)n;
  char *q = &p[i];
  return *q;
}

int walk_c(char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[0] + p[1])
{
  char *q = p + 1;
  [[maybe_unused]] char *e = p + n;
  return *(q - 1) + *q;
}

void store_c(char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[1] == 7)
{
  (void)n;
  *(p + 1) = 7;
}


int third_s(signed char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[2])
{
  (void)n;
  return *(p + 2);
}

int at_s(signed char *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[i])
{
  (void)n;
  return *(p + i);
}

int addr_s(signed char *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[i])
{
  (void)n;
  signed char *q = &p[i];
  return *q;
}

int walk_s(signed char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[0] + p[1])
{
  signed char *q = p + 1;
  [[maybe_unused]] signed char *e = p + n;
  return *(q - 1) + *q;
}

void store_s(signed char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[1] == 7)
{
  (void)n;
  *(p + 1) = 7;
}


int third_u(unsigned char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[2])
{
  (void)n;
  return *(p + 2);
}

int at_u(unsigned char *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[i])
{
  (void)n;
  return *(p + i);
}

int addr_u(unsigned char *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[i])
{
  (void)n;
  unsigned char *q = &p[i];
  return *q;
}

int walk_u(unsigned char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[0] + p[1])
{
  unsigned char *q = p + 1;
  [[maybe_unused]] unsigned char *e = p + n;
  return *(q - 1) + *q;
}

void store_u(unsigned char *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[1] == 7)
{
  (void)n;
  *(p + 1) = 7;
}
