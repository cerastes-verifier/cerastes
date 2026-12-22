// expect: rejected cerastes-ambiguous_source_text @ L11
// mode: c23, c++20
// twin: tests/scalar/source_digit_separator_closed_in_skipped_group.c
// Pins: (1) the listed limit (fail closed): in live text all compilers read `1'000` as a number, but the scan reads every line in every way, a skipped group's among them, so a comment that runs on after it is refused
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (1) and the record's own example, before the build with the rule exists: one error at line 11.
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 1000)
{
  return 1'000; /* a comment that runs on
                     to the next line */
}
