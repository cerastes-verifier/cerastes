// expect: rejected cerastes-line_directive_in_verify @ tests/scalar/headers/line_marker_last_flag3.h:L5
// mode: c23, c++20
// twin: tests/scalar/header_use.c
// Pins: 0011 item 4 (question 634): a linemarker with the system flag (3) on a header's last line: a user header cannot make later lines a system file, and the directive is refused wherever it stands
// Pre-registered from decision 0011 item 4 and question 634 (owner answer (a): line_directive_in_verify walks the source-file records), before the fix and before any run on it: rejected cerastes-line_directive_in_verify at the directive's line in the header (5)
#include <cerastes.h>

#include "../headers/line_marker_last_flag3.h"

int use(int x)
    CERASTES_REQUIRES(x >= 0)
{
  return x;
}
