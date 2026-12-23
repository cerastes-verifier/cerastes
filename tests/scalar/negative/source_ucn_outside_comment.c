// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/annotations/source_names_outside_ascii.c
// Pins: (4a) a universal character name outside comments, literals and header names, in a skipped group: with `#define qqqq 7` clang alone makes `\u00d7qqqq` two tokens, the second the macro
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4a) and session 11's probe (decision 0074 item 18 part (4)(a)), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
\u00d7qqqq
#endif
#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
