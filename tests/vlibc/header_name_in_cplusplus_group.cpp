// expect: verified
// expect: native-ok
// mode: c++20
// twin-exempt: the refusals of record 0083 item 10 are rejected tests (negative/header_name_*)
// Pins: record 0083 item 10: an include inside `#ifdef __cplusplus` counts: the front end's listing marks it live.
// Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
#include <stdlib.h>
#ifdef __cplusplus
#include <cerastes.h>
#endif

int arm(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef CERASTES_H
  return 1;
#else
  return 2;
#endif
}
