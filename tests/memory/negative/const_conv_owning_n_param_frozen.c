// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/memory/const_conv_owning_n_param.c
// Pins: `OWNING_N` over a `const` pointee asks `write`, which a `const` array does not give
// Pre-registered from record 0078 and Audit C (S1, N5), before these files were first run
#include <cerastes.h>
#include <stddef.h>

void fill(int n, CERASTES_OWNING_N(n) const int *p)
    CERASTES_REQUIRES(n == 2);

int f(void)
{
  const int a[2] = {1, 2};
  fill(2, a);  // <- here
  return 0;
}
