// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected pragma_* tests (a rejected twin does not count for the twin rule)
// Pins: 0017, the amendment, item 3: a pragma that the front end skips in both readings of the program is not judged, in the file and in an own header: `#ifdef _MSC_VER` around `#pragma warning(...)` stays accepted
// Pre-registered from record 0017 (the amendment of 2026-12-26) before the code: verifies
#include <cerastes.h>
#include "headers/pragma_skipped.h"

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4100)
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif
