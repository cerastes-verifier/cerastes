// expect: error invariant-preserved @ L16
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_loop_one.c
// Pins: the body adds `*p`, which is 2: the invariant `s <= i` is not preserved
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 2;

int main(void)
{
  const int *p = &K;
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 5 && 0 <= s && s <= i)  // <- here
  CERASTES_DECREASES(5 - i)
  while (i < 5) {
    s += *p;
    i++;
  }
  (void)s;
  return 0;
}
