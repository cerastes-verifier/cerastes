// expect: rejected cerastes-ambiguous_source_text @ L8
// expect: frontend-warning extra_text_in_pp_directive @ L8
// expect: frontend-warning nested_comment @ L10
// mode: c23, c++20
// twin: tests/scalar/source_include_forward_slash_skipped_group.c
// Pins: (2) a backslash in a literal after the name on an include line: gcc reads it without escapes and opens no comment (SEEN is 1), the front end opens one (SEEN is 0, so `r == 0` was proved). The second expected warning, `nested_comment`, is the front end's for the `//*/` inside its comment: added after the first run on c2
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (2) and M4.6 session 11's il-analyst report 4 (H10, h9.c), before the build with the rule exists: one error at line 8.
#include <stddef.h> '\'' /*
#define SEEN 1
//*/
#ifndef SEEN
#define SEEN 0
#endif

#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
