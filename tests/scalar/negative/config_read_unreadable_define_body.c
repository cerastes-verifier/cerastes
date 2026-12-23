// expect: rejected cerastes-preprocessor_scan_incomplete @ L1
// expect: rejected cerastes-preprocessor_scan_incomplete @ L9
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A4 (the c7 fix, question 667): a `#define` of the verified file whose replacement list the reader cannot read exactly (`0$'"'`, as in config_read_command_line_unreadable_body.c) is refused with `preprocessor_scan_incomplete` instead of being read up to the failure; the live `__OPTIMIZE__` after it is no longer unseen
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (and record 0074 item 18 for the `__COUNTER__` channel), Audit A3 (build/m4.6/s10/audits/a3/p/(none; the main-file form of n/h1_header_body.c)) and Audit A4 (build/m4.6/s10/auditor-report-a4-1.md, its probe n/h1_header_body.c), before the first run of this file on c7 (c7 is the build that refuses it): one error at the `#define` line, L8 (the main-file form; the audit saw, for the same body in a user header, two errors: the file text at the header's line 1 and the `#define` at its line 2: the header form is config_read_unreadable_define_body_header.c, and what c7 gives is written there). The test-mutator confirms or corrects the line on c7 (question 160). CORRECTED after its first run on c7 (question 160): the expectation was one error at the `#define` line; c7 reports two for one cause, as the audit saw for the header form: the file's text at L1 ("a quote after the number at line 9, which holds `$`...") and the `#define` at L9 ("the replacement list of the macro "X" cannot be read exactly"); the line moved from L8 to L9 with the second `expect:` line.
#include <cerastes.h>
#define DROP(x)
#define X DROP(0$'"') __OPTIMIZE__
#if X + 0
#define SEEN 1
#else
#define SEEN 0
#endif
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
