// expect: rejected cerastes-unsupported_expression @ L16
// mode: c23, c++20
// twin: tests/memory/const_conv_owning_n_param.c
// Pins: the marker is accepted, but a `static const` array passed to it stays refused (record 0075 item 11)
// Pre-registered from record 0078 and Audit C (S1, N5), before these files were first run
#include <cerastes.h>
#include <stddef.h>

void fill(int n, CERASTES_OWNING_N(n) const int *p)
    CERASTES_REQUIRES(n == 2);

static const int K[2] = {1, 2};

int f(void)
{
  fill(2, K);  // <- here
  return 0;
}
