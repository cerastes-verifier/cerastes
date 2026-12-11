// expect: rejected concat_yields_invalid_token @ L17
// expect: rejected concat_yields_invalid_token @ L20
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: 0074 item 18, the preprocessor channel (Audit G4 finding 1): an INVALID paste that EDG only warned about (#1665 `concat_yields_invalid_token`) and read again: `X ## 1e+_Pragma` is no token, the front end re-lexes `X1e + _Pragma` and runs the operator, while gcc and clang refuse the paste (here the ghost is erased, so another compiler never performs it); the scan reads `1e+_Pragma` as one pp-number. The fix makes the warning an error: refused at each paste's line
// Pre-registered from Audit G4 (auditor-report-7.md, finding 1, probe audit-g4/q01_invalid_paste_pragma.c), before any run (the fix build g5 does not exist yet): one `concat_yields_invalid_token` error per paste, at its line (the marked lines), EDG's own diagnostic named by its tag as the verify driver prints a front-end error (the audit's probe printed `warning #1665-D`; the fix is to make it an error, `--diag_error=1665` or the like). UNSURE: the fix may instead report the identifier run in the pp-number as `preprocessor_state_change` (Audit G4 fix (b)), at the same lines; the edg-backend confirms the line and the form on g5, and a hand correction is possible (question 160)
#include <cerastes.h>

#define CAT(a, b) a##b
#define X1e 0
#define N 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = CAT(X, 1e+_Pragma)("push_macro(\"N\")") 0);  // <- here
#undef N
#define N 2
  CERASTES_GHOST(int h = CAT(X, 1e+_Pragma)("pop_macro(\"N\")") 0);  // <- here2
  return N;
}
