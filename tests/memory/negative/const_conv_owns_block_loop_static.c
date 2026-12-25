// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/memory/const_conv_owns_block_loop.c
// Pins: the block atom in the invariant is read over a `static const` array and fails: the array is no allocation
// Pre-registered from record 0078 and Audit C (S1, N5), before these files were first run
#include <cerastes.h>
#include <stddef.h>

static const int K[1] = {0};

int f(void)
{
  const int *p = K;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_owns_block(p))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
    *(int *)p = i;
  }
  return K[0];
}
