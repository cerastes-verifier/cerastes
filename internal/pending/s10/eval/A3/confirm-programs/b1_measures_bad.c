#include <cerastes.h>
void m_wrap_step(void) { unsigned i = 0; unsigned n = 5;
  CERASTES_DECREASES(n - i)
  while (i != n) { i += 2u; } }
void m_down_wrap(void) { unsigned i = 3;
  CERASTES_DECREASES(i)
  while (i != 100u) { i = i - 1u; } }
void m_for_ge0(void) { unsigned i;
  CERASTES_DECREASES(i)
  for (i = 3; i >= 0u; i--) { ; } }
void m_signed_neg(void) { int i = 0;
  CERASTES_INVARIANT(i >= 0 && i <= 1000000) CERASTES_DECREASES(5 - i)
  while (i != 5) { i = i + 2 <= 1000000 ? i + 2 : 0; } }
void m_uchar(void) { unsigned char c = 3;
  CERASTES_DECREASES(c)
  while (c != 100) { c = (unsigned char)(c - 1); } }
void m_ull(void) { unsigned long long k = 1;
  CERASTES_DECREASES(0xFFFFFFFFFFFFFFFFull - k)
  while (k != 0) { k = k + 2u; } }
void m_conv(void) { int i = 3;
  CERASTES_INVARIANT(i >= -100 && i <= 3) CERASTES_DECREASES((unsigned)i)
  while (i != -200) { i = i > -100 ? i - 1 : 3; } }
void m_cond(void) { unsigned i = 0;
  CERASTES_DECREASES(i < 5u ? 5u - i : 0u)
  while (i < 10u) { if (i < 5u) { i = i + 1u; } } }
void m_mod(void) { unsigned i = 7;
  CERASTES_DECREASES(i % 8u)
  while (i != 9u) { i = i - 1u; } }
int main(void) { return 0; }
