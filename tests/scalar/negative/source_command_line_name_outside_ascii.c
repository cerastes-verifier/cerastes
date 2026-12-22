// expect: rejected cerastes-ambiguous_source_text @ none
// mode: c23, c++20
// verify-options: -DX=×1
// twin: tests/annotations/source_names_outside_ascii.c
// Pins: (4a) the replacement text of a macro of the command line is read by part (4) too: `-DX=×1`, unused, has no line to name
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4a) and the record's part (4), before the build with the rule exists: one error with no position (the macro is defined on the command line).
#include <cerastes.h>

#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
