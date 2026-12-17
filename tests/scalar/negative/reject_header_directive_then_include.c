// expect: rejected cerastes-line_directive_in_verify @ tests/scalar/headers/line_include_after.h:L5
// expect: rejected cerastes-line_directive_in_verify @ tests/scalar/headers/line_include_after.h:L10
// mode: c23, c++20
// twin: tests/scalar/header_use.c
// Pins: 0011 item 4 (question 634): a header with a linemarker pair (an opener, a closing marker that names another file) and then an #include: exactly two errors, one per directive (lines 5 and 10 of the header), and no third error for the lines the included file's records make after the pair (before the fix a record that was resumed after an included file was visited twice and a third, bogus, line was reported: 5, 10, 11 on the base binary)
// Pre-registered from fix-design.md 1.1 and 1.7 (b) (probe s_include_after_pair: base reports the directives' lines and a third line, the walk reports two), before any run on the fixed binary
#include <cerastes.h>

#include "../headers/line_include_after.h"

int use(int x)
    CERASTES_REQUIRES(x >= 0)
{
  return include_after_use_h(x);
}
