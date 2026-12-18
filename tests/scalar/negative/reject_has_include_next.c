// expect: rejected cerastes-unsupported_expression @ tests/scalar/negative/headers/has_include_next_quoted.h:L1
// mode: c23, c++20
// twin: tests/annotations/macro_channel_paste_sinf_undef.c
// Pins: record 0075 item 10 (h), question 642: `__has_include_next` written in a verified file is refused like `__has_include` (reject_has_include.c): the same condition on which files exist where cerastes runs (here the search continues past the directory of the including file), so the same refusal at the directive's line, `unsupported_expression`, verify mode only (the text is not checked by the harness: rejtexts.py). The operator is in a quoted header of the program because in the primary source file the front end adds its own discretionary warning (#2525-D: __has_include_next cannot be used in the primary source file) beside the refusal; the primary-file form is refused too (edg-backend-c3's probes h1.c and h3.cpp)
// Pre-registered from record 0075 item 10 (h), question 642 (edg-backend-c3 report 2, probes h1.c, h3.cpp), before any run through run_tests.py: rejected cerastes-unsupported_expression at line 1 of headers/has_include_next_quoted.h, both modes
#include <cerastes.h>
#include "headers/has_include_next_quoted.h"

int main(void)
{
  return HAVE_NEXT;
}
