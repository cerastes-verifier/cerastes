// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 7: a + k in a check forms an address: one past the end (k == 3 over three elements) passes the bound row, which is a row of the check; the ordering is a statement
// Pre-registered from record 0065 item 7 (Part C), before any run: verifies
#include <cerastes.h>

void use(void)
{
  int a[3] = {1, 2, 3};
  int k = 3;
  CERASTES_CHECK(a + k >= a);
  (void)a[0];
  a[0] = k;
}
