// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected pragma_* tests (a rejected twin does not count for the twin rule)
// Pins: 0017, the amendment of 2026-12-26: `#pragma GCC diagnostic push` and `pop` are on the list of accepted pragmas (the old pin refused them, #1675)
#include <cerastes.h>

#pragma GCC diagnostic push
int f(void)
{
  return 1;
}
#pragma GCC diagnostic pop
