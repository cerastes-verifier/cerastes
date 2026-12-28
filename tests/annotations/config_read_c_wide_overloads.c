// expect: verified
// expect: native-ok
// mode: c23
// Pins: record 0011's amendment of 2026-12-28, item (5): C has one `wcschr` for every build, so the names are the program's and the platform's own to use in C.
// Pre-registered from the record, before edg-backend-B's rule was in the binary.
#include <wchar.h>
#include <cerastes.h>
#define FIND wcschr

int arm(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef FIND
  return 1;
#else
  return 2;
#endif
}
