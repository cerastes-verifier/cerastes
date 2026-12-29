// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0083 item 10: `#include <stdlib.h>` and then `#include <cerastes.h>`, first of all: the second line leaves no file record and still counts, and `CERASTES_H` is what both builds define.
// Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
#include <stdlib.h>
#include <cerastes.h>

int arm(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef CERASTES_H
  return 1;
#else
  return 2;
#endif
}
