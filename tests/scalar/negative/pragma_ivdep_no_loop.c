// expect: rejected cerastes-unsupported_pragma @ L9
// expect: frontend-warning pragma_must_precede_statement @ L9
// mode: c23, c++20
// twin: tests/scalar/pragma_diagnostic_ok.c
// Pins: 0017, the amendment: the list is a last gate that a warning does not switch off: `#pragma GCC ivdep` away from any loop gets EDG's #607 and is still refused. Accepted, a warning would be counted as a report and the pragma would pass
// Pre-registered from record 0017 and record 0011's amendment (the last gate) before the code
#include <cerastes.h>

#pragma GCC ivdep
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
