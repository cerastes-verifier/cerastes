// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 12: the `void *` result discarded under an explicit `(void)`: the call is an ordinary statement and its effect on the array is read
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: verifies [reasoned from the contract text of fd179cd and the audit's probe b70 (verified there); no run of this file yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

char cleared(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[4];
  (void)memset(a, 0, 4);
  return a[2];
}
