// expect: rejected cerastes-preprocessor_state_change @ L9
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: the control of pp_counter_hidden_digsep.c (Audit A2's e02c): blanks between the tokens, so the scan reads the live `__COUNTER__`: refused `preprocessor_state_change` at its line (c5 already)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" and Audit A2 (build/m4.6/s10/auditor-report-a2-1.md, its probe j1/e02c_counter_control.c), before any run on c6 (it is not frozen yet): as the control on c5. The test-mutator confirms or corrects the line on c6 (question 160).
#include <cerastes.h>
#define DROP(x)
int a = DROP(0 '$' '"') __COUNTER__ DROP('"' '9' 9);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
