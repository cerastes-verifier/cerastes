// expect: verified
// expect: native-ok
// c-only: unreachable is a macro of <stddef.h> in C23 only
// Pins: 0083 item 4 (c): behind a bare <stdlib.h> there is no unreachable, as in every build
// Pre-registered from record 0083 "Tests" item 4, before any run of this file: verifies
#include <stdlib.h>
#include <cerastes.h>

int which(void)
    CERASTES_ENSURES(r, r == 0)
{
#ifdef unreachable
  return 1;
#else
  return 0;
#endif
}
