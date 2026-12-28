// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0083 item 4 (c): a later <stddef.h> still gives offsetof behind a bare <stdlib.h>
// Pre-registered from record 0083 "Tests" item 4, before any run of this file: verifies
#include <stdlib.h>
#include <stddef.h>
#include <cerastes.h>

int which(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef offsetof
  return 1;
#else
  return 0;
#endif
}
