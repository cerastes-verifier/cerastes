// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 12: the `void *` result of a byte-range routine converted back by an explicit cast to `char *`: subscripted, offset by one, returned
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: verifies [reasoned from the contract text of fd179cd and the audit's probe b73, b74, c17 (verified there); no run of this file yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

char indexed(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[4];
  return ((char *)memset(a, 0, 4))[1];
}

char shifted(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[4];
  char *q = (char *)memset(a, 0, 4) + 1;
  return q[0];
}

char *returned(char *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4))
    CERASTES_ENSURES(r, cerastes_owns_range(a, 4) && r == a && a[3] == 0)
{
  return (char *)memset(a, 0, 4);
}
