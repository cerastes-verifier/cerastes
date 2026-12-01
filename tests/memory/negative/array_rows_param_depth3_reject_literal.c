// expect: rejected cerastes-unsupported_type @ L11
// mode: c23
// c-only: in C++ every array compound literal is rejected earlier as unsupported_expression (decision 0063 item 12), so the form of this pin (unsupported_type at a three-dimensional literal) is C only
// twin: tests/memory/matrix_depth3.c
// Pins: 0064 item 13 (Three dimensions, "As built in the continuation's fourth session"): a three-dimensional array compound literal ((int[2][2][2]){...}) stays rejected in C (unsupported_type at the literal); in C++ the same literal is rejected by the older rule for every array compound literal (decision 0063 item 12: unsupported_expression), which is why this file is C only
// Pre-registered from edg-backend report 10 Part B (probe bn10_compound_literal_cube.c: unsupported_type at the literal, measured in C), before any run on the joined build j3; the C++ row of the first run on j5 (unsupported_expression at the same line, decision 0063 item 12) is why the form moved out of reject_declarations.c: a correction after the first run, listed in report 11
#include <cerastes.h>

int use_literal(void)
{
  int* p = (int[2][2][2]){{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}[0][0];  // <- here
  return p[1];
}
