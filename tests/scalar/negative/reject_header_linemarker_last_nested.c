// expect: rejected cerastes-line_directive_in_verify @ tests/scalar/headers/line_marker_last.h:L5
// mode: c23, c++20
// twin: tests/scalar/header_use.c
// Pins: 0011 item 4 (question 634): the header whose last line is a linemarker is reached through another quoted header, whose own lines follow the include (the includer resumes after the nested one); the error is reported in the nested header
// Pre-registered from decision 0011 item 4 and question 634 (owner answer (a): line_directive_in_verify walks the source-file records), before the fix and before any run on it: rejected cerastes-line_directive_in_verify at the nested header's directive line (5)
#include <cerastes.h>

#include "../headers/line_marker_last_outer.h"

int use(int x)
    CERASTES_REQUIRES(x >= 0)
{
  return x;
}
