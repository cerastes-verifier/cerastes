#include <cerastes.h>
unsigned m_step(unsigned n) CERASTES_REQUIRES(n % 2u == 0u) { unsigned i = 0;
  CERASTES_INVARIANT(i <= n && i % 2u == 0u) CERASTES_DECREASES(n - i)
  while (i != n) { i += 2u; }
  return i; }
unsigned m_down(unsigned i) {
  CERASTES_DECREASES(i)
  while (i != 0u) { i = i - 1u; }
  return i; }
int main(void) { (void)m_step(4u); (void)m_down(3u); return 0; }
