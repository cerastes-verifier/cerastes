// expect: rejected cerastes-preprocessor_state_change @ tests/annotations/headers/pp_pragma.h:L1
// expect: rejected cerastes-preprocessor_state_change @ tests/annotations/headers/pp_pragma.h:L2
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: 0074 item 18, the preprocessor channel: `_Pragma` in a user header that is not a system header (tests/annotations/headers/pp_pragma.h L1 and L2, two macros used in the ghost initializers of this file): refused at the header's lines, `file:L` form; nothing is reported in this file
// Pre-registered from record 0074 item 18's new paragraph "The preprocessor channel" (Audit G, auditor-report-2.md, the owner's answer to Q-s3-4), before any run: one rejection per marked token, at the token's line. The tag `annotation_macro_changed` was a PLACEHOLDER: the edg-backend has not settled the real tag; it reports it and the test-mutator corrects the form of the expect lines (the tag), never a line or the verdict, after the first run (question 160) with the reason written in this header | CORRECTED after g2 (question 160): the edg-backend reports the real tag `preprocessor_state_change` (edg-backend-p-report-1.md); only the form of the expect lines changed, never a line or the verdict
#include <cerastes.h>
#include "../headers/pp_pragma.h"
#define N 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = 0 PP_SAVE);
#undef N
#define N 2
  CERASTES_GHOST(int h = 0 PP_RESTORE);
  return N;
}
