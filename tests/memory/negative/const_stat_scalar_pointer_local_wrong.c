// expect: error invariant-preserved @ L16
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_pointer_local.c
// Pins: the read through the pointer local is 3: the invariant `s <= 2 * i` is not preserved
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 3;

int triple(void)
{
  const int *p = &K;
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 2 * i)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += *p;
    i++;
  }
  return s;
}

int main(void)
{
  return 0;
}
