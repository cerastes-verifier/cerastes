// expect: rejected cerastes-preprocessor_scan_incomplete @ none
// mode: c23, c++20
// verify-options: "-DX=DROP(0$'\"') __COUNTER__"
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: the `__COUNTER__` channel of tests/scalar/negative/config_read_command_line_unreadable_body.c (record 0074 item 18): a command-line macro whose replacement list the reader cannot read exactly is refused with `preprocessor_scan_incomplete` and no position, so the live `__COUNTER__` after `0$'"'` is not left unseen. No native-ok: the native compile gets no -D
// Pre-registered from record 0074 item 18, Audit A3 (build/m4.6/s10/audits/a3/p/q06k_counter_body.c with def_k.txt) and Audit A4 (build/m4.6/s10/auditor-report-a4-1.md, its probe q06k + def_k), before the first run of this file on c7 (c7 is the build that refuses it): one error, no position (the audit saw one). The test-mutator confirms or corrects the line on c7 (question 160).
#include <cerastes.h>
#define DROP(x)
int a = X;
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
