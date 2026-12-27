// expect: rejected cerastes-unsupported_pragma @ L15
// expect: rejected cerastes-unsupported_pragma @ L16
// expect: frontend-warning exp_string_literal @ L16
// expect: rejected cerastes-unsupported_pragma @ L17
// expect: rejected cerastes-unsupported_pragma @ L18
// mode: c23, c++20
// twin: tests/scalar/pragma_diagnostic_ok.c
// Pins: 0017, the amendment: the accepted `GCC diagnostic` lines are exactly `push`, `pop`, or `ignored`, `warning` or `error` and ONE string: one word more, no string, two strings and `fatal` are refused. EDG takes each in silence or with a warning, so the list has to read the whole line. The first four lines and the last are accepted: a refusal of `ignored` or `warning` adds a report and fails the test
// Pre-registered from record 0017 (the amendment of 2026-12-26) and table T-G before the code
#include <cerastes.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic warning "-Wshadow"
#pragma GCC diagnostic push junk
#pragma GCC diagnostic ignored
#pragma GCC diagnostic ignored "-Wunused" "-Wshadow"
#pragma GCC diagnostic fatal "-Wshadow"
#pragma GCC diagnostic pop
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
