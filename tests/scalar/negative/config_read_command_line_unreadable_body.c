// expect: rejected cerastes-preprocessor_scan_incomplete @ none
// mode: c23, c++20
// verify-options: "-DX=DROP(0$'\"') __OPTIMIZE__"
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A3/A4 (the c7 fix, question 667): the replacement list of a macro of the command line that the reader cannot read exactly (here `0$'"'`: a quote after a number that holds `$`, which gcc and clang read as a number and a character literal and a naive reader as a digit separator) is refused with `preprocessor_scan_incomplete` and no position, instead of being read up to the failure: the live `__OPTIMIZE__` after it is not seen, and gcc and clang -O2 take `SEEN` as 1 where the verifier read 0. No native-ok: the native compile gets no -D
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (and record 0074 item 18 for the `__COUNTER__` channel), Audit A3 (build/m4.6/s10/audits/a3/p/q06_cmdline_body.c with def_a.txt) and Audit A4 (build/m4.6/s10/auditor-report-a4-1.md, its probe q06 + def_a), before the first run of this file on c7 (c7 is the build that refuses it): one error, no position (the audit saw one, `the replacement list of the macro "X", defined on the command line, cannot be read exactly`); the control with a blank (def_a_ctl) is the two config_macro_read errors of config_read_command_line.c. The test-mutator confirms or corrects the line on c7 (question 160).
#include <cerastes.h>
#define DROP(x)
#if X + 0
#define SEEN 1
#else
#define SEEN 0
#endif
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
