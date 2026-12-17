// expect: rejected cerastes-line_directive_in_verify @ tests/scalar/headers/line_two_last.h:L5
// expect: rejected cerastes-line_directive_in_verify @ tests/scalar/headers/line_two_last.h:L6
// mode: c23, c++20
// twin: tests/scalar/header_use.c
// Pins: 0011 item 4 (question 634): two directives in a row at the end of a quoted program header (a #line, then a #line with a file name; no line follows them) are two records of the front end, and each is refused at its own line: one error per directive, 2 errors in all (the lookup table of sequence numbers named only the first, so before the fix the second directive was not reported)
// Pre-registered from fix-design.md 1.1 and 1.7 (a) (probe h_two_last: base reports the first line only, the walk of the source-file records reports both: lines 2 and 3 of the probe), before any run on the fixed binary: both directives' lines in the header (5 and 6), nothing in the includer
#include <cerastes.h>

#include "../headers/line_two_last.h"

int use(int x)
    CERASTES_REQUIRES(x >= 0)
{
  return two_last_h(x);
}
