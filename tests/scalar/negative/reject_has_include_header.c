// expect: rejected cerastes-unsupported_expression @ tests/scalar/negative/headers/has_include_quoted.h:L1
// mode: c23, c++20
// twin: tests/annotations/macro_channel_paste_sinf_undef.c
// Pins: record 0075 item 10 (h), question 642: `__has_include` written in a quoted header of the program (not a system or library file) is refused at the header's line, like one in the main file (reject_has_include.c): the scan covers every file of the program's own, and only those (the twin's system header keeps its own)
// Pre-registered from record 0075 item 10 (h), question 642 (edg-backend-c3 report 2, probe h4.c with hdr_has.h: refused at the header's line 1), before any run through run_tests.py: rejected cerastes-unsupported_expression at line 1 of headers/has_include_quoted.h, both modes
#include <cerastes.h>
#include "headers/has_include_quoted.h"

int main(void)
{
  return HAVE_BIN;
}
