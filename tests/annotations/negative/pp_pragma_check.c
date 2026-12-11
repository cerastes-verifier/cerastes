// expect: rejected cerastes-preprocessor_state_change @ L14
// expect: rejected cerastes-preprocessor_state_change @ L17
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: 0074 item 18, the preprocessor channel: the same push_macro/pop_macro pair in two `CERASTES_CHECK`s (auditor probe m08_push_pop_check.c)
// Pre-registered from record 0074 item 18's new paragraph "The preprocessor channel" (Audit G, auditor-report-2.md, the owner's answer to Q-s3-4), before any run: one rejection per marked token, at the token's line. The tag `annotation_macro_changed` was a PLACEHOLDER: the edg-backend has not settled the real tag; it reports it and the test-mutator corrects the form of the expect lines (the tag), never a line or the verdict, after the first run (question 160) with the reason written in this header | CORRECTED after g2 (question 160): the edg-backend reports the real tag `preprocessor_state_change` (edg-backend-p-report-1.md); only the form of the expect lines changed, never a line or the verdict
#include <cerastes.h>
#define N 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_CHECK(1 _Pragma("push_macro(\"N\")"));  // <- here
#undef N
#define N 2
  CERASTES_CHECK(1 _Pragma("pop_macro(\"N\")"));  // <- here2
  return N;
}
