// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0083 item 4 (c): the shim takes from <stddef.h> only size_t (and NULL): behind a bare <stdlib.h> there is no offsetof, as in every build
// Pre-registered from record 0083 item 4 (c) and "Tests" item 4, before any run of this file: verifies
#include <stdlib.h>
#include <cerastes.h>

int which(void)
    CERASTES_ENSURES(r, r == 0)
{
#ifdef offsetof
  return 1;
#else
  return 0;
#endif
}
