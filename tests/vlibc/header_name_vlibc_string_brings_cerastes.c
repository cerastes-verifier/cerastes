// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the refusals of record 0083 item 10 are rejected tests (negative/header_name_*)
// Pins: record 0083 item 10: `<vlibc/string.h>` includes `<cerastes.h>`, so the line counts for both.
// Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
#include <stdlib.h>
#include <vlibc/string.h>

int arm(void)
    CERASTES_ENSURES(r, r == 1)
{
#if defined(CERASTES_H) && defined(VLIBC_STRING_H)
  return 1;
#else
  return 2;
#endif
}
