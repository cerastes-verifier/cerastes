// expect: verified
// expect: native-ok
// mode: c++20
// twin-exempt: the must-fail counterparts are the rejected attr_* tests (a rejected twin does not count for the twin rule)
// Pins: 0011, the amendment, (a): a name on the list is accepted by name where cerastes reads nothing of the entry (on a namespace). The dropped positions and the `using` ones are native-refused or warn: the rejected attr_* tests hold them
// Pre-registered from record 0011 (the amendment of 2026-12-26) and table T-A before the code: verifies
#include <cerastes.h>

namespace [[deprecated]] M
{
}

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
