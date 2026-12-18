// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/annotations/macro_channel_paste_sinf_undef.c
// Pins: record 0075 item 10 (h), question 642: `__has_include` written in a verified file is refused (M8): it picks a branch by whether a file exists where cerastes runs, so a verdict could hold only because a file exists on the verifying machine (Audit C1's re-read: a program whose check held only because a file existed). The twin includes a system header that evaluates `__has_include_next` itself (libc++'s <math.h>): system and library files keep theirs. A form a macro builds by pasting tokens (`#define H(x) __has_##x`) is refused from the front end's macro invocation records (record 0075 item 10 (l), question 647: tests/memory/negative/lit_reject_has_include_pasted.c). The refusal is `unsupported_expression` at the directive's line, verify mode only; the text names item 10 (h) and question 642 (not checked by the harness: rejtexts.py)
// Pre-registered from record 0075 item 10 (h), question 642 (edg-backend-c3 report 2, probes h1.c, h3.cpp), before any run through run_tests.py: rejected cerastes-unsupported_expression at the directive's line, both modes
#include <cerastes.h>
int f(void)
{
#if __has_include("no_such_file.bin")  // <- here
  return 1;
#else
  return 2;
#endif
}

int main(void)
{
  return f() - 2;
}
