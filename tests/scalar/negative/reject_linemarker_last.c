// expect: rejected cerastes-line_directive_in_verify @ L14
// expect: frontend-warning last_line_incomplete @ L14
// mode: c23, c++20
// twin: tests/scalar/if_else.c
// Pins: 0011 item 4: a linemarker on the primary file's own last line (no newline after it) is refused at that line; the missing-newline warning is listed
// Pre-registered from decision 0011 item 4 and question 634 (a control of the walk of the primary file: it already refuses these today, but at the line BEFORE the directive, see the report): rejected cerastes-line_directive_in_verify at the last line; the base binary reports it one line earlier
#include <cerastes.h>

int renumbered(int x)
    CERASTES_REQUIRES(x >= 0)
{
  return x;
}
# 1 "x.h"