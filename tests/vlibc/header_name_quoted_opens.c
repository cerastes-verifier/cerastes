// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the quoted form that does not count is a rejected test (negative/header_name_quoted_after_shim.c)
// Pins: record 0083 item 10: a quoted spelling counts where the front end's file record says that this line opened the file: `"cerastes.h"` as the first include.
// Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
#include "cerastes.h"

int arm(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef CERASTES_H
  return 1;
#else
  return 2;
#endif
}
