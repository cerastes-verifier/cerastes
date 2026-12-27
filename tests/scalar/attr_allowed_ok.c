// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected attr_* tests (a rejected twin does not count for the twin rule)
// Pins: 0011, the amendment "every written attribute is accounted for": a name on the list is accepted by name in a position the front end keeps; `noreturn` on a function is accepted by the entry the encoder visits. A dropped position is native-refused or warns (#1866), so the rejected attr_dropped_* tests hold the accepted ones there
// Pre-registered from record 0011 (the amendment of 2026-12-26) and table T-A before the code: verifies
#include <cerastes.h>
#include <stdlib.h>

enum [[maybe_unused]] E2 { a2 };

__attribute__((noreturn)) void stop(void);

int f(int x)
    CERASTES_REQUIRES(x == 0)
    CERASTES_ENSURES(r, r == 0)
{
  if (x != 0)
  {
    stop();
  }
  return x;
}
