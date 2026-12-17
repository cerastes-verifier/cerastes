// expect: rejected cerastes-line_directive_in_verify @ tests/scalar/headers/line_marker_last.h:L5
// mode: c23, c++20
// twin: tests/scalar/header_use.c
// Pins: 0011 item 4 (question 634, SYS3's q16b.c): a linemarker on the last line of a quoted program header (no line follows it) is refused at that line in the header; before the fix the run reached Silicon (exit 3 through the hook, on the session-5 base binary)
// Pre-registered from decision 0011 item 4 and question 634 (owner answer (a): line_directive_in_verify walks the source-file records), before the fix and before any run on it: rejected cerastes-line_directive_in_verify at the directive's line in the header (5), the header's last line
#include <cerastes.h>

#include "../headers/line_marker_last.h"

int use(int x)
    CERASTES_REQUIRES(x >= 0)
{
  return x;
}
