// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected pragma_* tests (a rejected twin does not count for the twin rule)
// Pins: 0017, the amendment "a closed list of accepted pragmas": `GCC diagnostic` with `push`, `pop` and `error` and one plain string is accepted, however the line is written (`# pragma`, `%:pragma`, a comment between its words). A refusal would be a false alarm. `ignored` and `warning` cannot stand in a native-ok test: negative/pragma_diagnostic_forms.c holds them
// Pre-registered from record 0017 (the amendment of 2026-12-26) before the code: verifies
#include <cerastes.h>

#pragma GCC diagnostic push
#  pragma GCC diagnostic error "-Wshadow"
%:pragma GCC diagnostic error "-Wsign-compare"
#pragma GCC /* between the words */ diagnostic push
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
#pragma GCC diagnostic pop
#pragma GCC diagnostic pop
