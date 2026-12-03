// expect: rejected expr_not_arithmetic @ L12
// expect: rejected incompatible_operands @ L17
// mode: c23
// c-only: the error tags are EDG's own and differ by language (#32 expr_not_arithmetic in C, #2138 in C++: the .cpp twin of this file)
// twin: tests/memory/ptr_arith_sub.c
// Pins: 0065 item 2 (last sentence) and item 1 (row 4): i - p is not an expression of any compiler (clang and GCC refuse it) and cerastes' front end refuses it before the back end (EDG #32 in C, #2138 in C++: measured with the frozen front end); i < p is warning #42-D in cerastes-fe in C but verify mode makes #42 an error (--diag_error=42, src/driver/verify_main.cpp), as C++'s front end does anyway, so it is an EDG error under cerastes verify in both modes (the pointer-and-integer comparison of item 1's row 4, M8, never reaches the encoder). A `rejected` test, not frontend-error: the harness's front-end run does not carry verify's options. EDG's errors stop the back end, so these rows live apart from ptr_arith_reject_pointee.c's encoder rows; one file per mode because the tag of i - p differs
// Pre-registered from record 0065 items 1 and 2 and the front-end measurement of report 3 (the i < p row from report 3's offer), before any run
#include <cerastes.h>

long minus(int *p, int i)
{
  return i - p;  // <- here
}

int less(int *p, int i)
{
  return i < p;  // <- here
}
