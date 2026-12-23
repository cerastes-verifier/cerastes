// expect: rejected cerastes-preprocessor_state_change @ L9
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: Audit A2's B2 for the `__COUNTER__` channel (record 0074 item 18, which the same shared reader serves): `DROP(0'$' '"')` hid the live `__COUNTER__` from the scan, so the program reached Viper on c5 (the control with blanks is refused); refused at the line of the use
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" and Audit A2 (build/m4.6/s10/auditor-report-a2-1.md, its probe j1/e02_counter_hidden.c), before any run on c6 (it is not frozen yet): `preprocessor_state_change` at the line of `__COUNTER__`, as the control (e02c) gives on c5. The test-mutator confirms or corrects the line on c6 (question 160).
#include <cerastes.h>
#define DROP(x)
int a = DROP(0'$' '"') __COUNTER__ DROP('"' '9'9);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
