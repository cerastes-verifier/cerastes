// expect: verified
// expect: native-ok
// Pins: 0075 item 12 (C++): `static_cast<char *>` of the `void *` result of `std::memset`, read through the pointer
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: verifies [reasoned from the contract text of fd179cd and the audit's probe c05 (verified there); no run of this file yet]
#include <cstring>
#include <cerastes.h>
#include <cstddef>

char fill(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[4];
  char *q = static_cast<char *>(std::memset(a, 0, 4));
  return q[1];
}
