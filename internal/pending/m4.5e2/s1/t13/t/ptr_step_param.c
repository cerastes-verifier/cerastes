// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 6: the six update forms on a pointer parameter's copy under owns_range(p, n): the formal p of the contract is unchanged, the body's copy moves, and the cell read through it is the range's p[k]
// Pre-registered from record 0065 item 6, before any run: verifies
#include <cerastes.h>

int inc_post(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[1])
{
  (void)n;
  p++;
  return *p;
}

int inc_pre(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[1])
{
  (void)n;
  ++p;
  return *p;
}

int dec_post(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[1])
{
  (void)n;
  p = p + 2;
  p--;
  return *p;
}

int dec_pre(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[1])
{
  (void)n;
  p = p + 2;
  --p;
  return *p;
}

int add(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[2])
{
  (void)n;
  p += 2;
  return *p;
}

int sub(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[0])
{
  (void)n;
  p = p + 2;
  p -= 2;
  return *p;
}
