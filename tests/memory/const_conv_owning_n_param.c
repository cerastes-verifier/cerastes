// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: `CERASTES_OWNING_N(n)` on a parameter that points to `const`: the caller passes its own array
// Pre-registered from record 0078 and Audit C (S1, N5), before these files were first run
#include <cerastes.h>
#include <stddef.h>

void fill(int n, CERASTES_OWNING_N(n) const int *p)
    CERASTES_REQUIRES(n == 2);

int f(void)
{
  int a[2] = {1, 2};
  fill(2, a);
  return 0;
}
