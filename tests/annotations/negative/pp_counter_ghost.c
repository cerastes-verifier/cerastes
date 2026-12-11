// expect: rejected cerastes-preprocessor_state_change @ L13
// expect: rejected cerastes-preprocessor_state_change @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: 0074 item 18, the preprocessor channel: `__COUNTER__` in a ghost initializer and in real code (auditor probe m01_counter_ghost.c): another compiler erases the ghost statement, so the real `__COUNTER__` is 0 there and 1 under cerastes; both tokens are refused at their lines
// Pre-registered from record 0074 item 18's new paragraph "The preprocessor channel" (Audit G, auditor-report-2.md, the owner's answer to Q-s3-4), before any run: one rejection per marked token, at the token's line. The tag `annotation_macro_changed` was a PLACEHOLDER: the edg-backend has not settled the real tag; it reports it and the test-mutator corrects the form of the expect lines (the tag), never a line or the verdict, after the first run (question 160) with the reason written in this header | CORRECTED after g2 (question 160): the edg-backend reports the real tag `preprocessor_state_change` (edg-backend-p-report-1.md); only the form of the expect lines changed, never a line or the verdict
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = __COUNTER__);  // <- here
  int x = __COUNTER__;  // <- here2
  return x;
}
