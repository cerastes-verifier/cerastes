// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011's amendment of 2026-12-28, item (3): a `#define` of a listed name is the program's own text, no read: `_GLIBCXX_ASSERTIONS` defined before the library header is accepted.
// Pre-registered from the record, before edg-backend-B's rule was in the binary.
#define _GLIBCXX_ASSERTIONS 1
#include <string>
#include <cerastes.h>

int arm(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
