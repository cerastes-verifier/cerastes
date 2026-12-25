// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: a `const` scalar whose address is NOT taken is no cell and may stand directly in a `switch` body
// Pre-registered from record 0078 item 2 (Part L), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

int f(int n)
    CERASTES_ENSURES(r, r == 0 || r == 4)
{
  int r = 0;
  switch (n) {
  case 1:;
    const int k = 4;
    r = k;
    break;
  }
  return r;
}
