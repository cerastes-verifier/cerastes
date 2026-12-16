// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0060 item 3 and 0061 over the three character types (item 1): a size_t count of a quantifier (a size_t binder) and a size_t loop with the measure n - i, which is of unsigned type, over a character range
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool zero_c(size_t k, const char *p, size_t n)
{
  return !(k < n) || p[k] == 0;
}

void clear_c(char *p, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(zero_c, p, n))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(zero_c, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    i++;
  }
}


CERASTES_PURE bool zero_s(size_t k, const signed char *p, size_t n)
{
  return !(k < n) || p[k] == 0;
}

void clear_s(signed char *p, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(zero_s, p, n))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(zero_s, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    i++;
  }
}


CERASTES_PURE bool zero_u(size_t k, const unsigned char *p, size_t n)
{
  return !(k < n) || p[k] == 0;
}

void clear_u(unsigned char *p, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(zero_u, p, n))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && cerastes_forall(zero_u, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    i++;
  }
}
