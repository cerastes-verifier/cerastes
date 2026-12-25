// expect: rejected cerastes-unsupported_expression @ L21
// mode: c23, c++20
// twin: tests/memory/const_conv_owns_range_offset.c
// Pins: the offset range is accepted, but a `static const` array passed to it stays refused: a read-only block is not passed to what owns it (record 0075 item 11)
// Pre-registered from record 0078 and Audit C (S1, N5), before these files were first run
#include <cerastes.h>
#include <stddef.h>

void setr(const int *p, int n)
    CERASTES_REQUIRES(n > 0 && n < 100 && cerastes_owns_range(p + 1, n))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n))
{
  (void)n;
  ((int *)p)[1] = 7;
}

static const int K[4] = {1, 2, 3, 4};

int f(void)
{
  setr(K, 3);  // <- here
  return K[0];
}
