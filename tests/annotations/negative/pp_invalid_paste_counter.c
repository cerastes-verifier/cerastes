// expect: rejected concat_yields_invalid_token @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: 0074 item 18, the preprocessor channel (Audit G4 finding 1, the `1e+__COUNTER__` variant): the same invalid paste with `__COUNTER__` as the re-lexed piece (the front end reads `X1e + __COUNTER__` and expands the counter); refused as an invalid paste at its line
// Pre-registered from Audit G4 (auditor-report-7.md, finding 1, probe audit-g4/the `1e+__COUNTER__` variant of q01_invalid_paste_pragma.c, not probed by the auditor), before any run (the fix build g5 does not exist yet): one `concat_yields_invalid_token` error at the marked line. UNSURE: the fix may also report `__COUNTER__` (the identifier run in the pp-number) as `preprocessor_state_change` at the same line, an extra expect line; the edg-backend confirms the line and the form on g5, and a hand correction is possible (question 160)
#include <cerastes.h>

#define CAT(a, b) a##b
#define X1e 0

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = CAT(X, 1e+__COUNTER__));  // <- here
  return 1;
}
