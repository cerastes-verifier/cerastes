// expect: error termination @ L19
// mode: c23, c++20
// twin: tests/memory/char_size_t_forall_measure.c
// Pins: 0013 and 0060 item 3: the measure n does not depend on the iteration (the positive's n - i of unsigned type does), so it does not decrease
// Pre-registered from record 0075 item 1 (Part A), before any run: termination at the marked line
#include <cerastes.h>
#include <stddef.h>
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
  CERASTES_DECREASES(n)  // <- here
  while (i < n) {
    p[i] = 0;
    i++;
  }
}
