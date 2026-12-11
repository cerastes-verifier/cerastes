// expect: rejected cerastes-preprocessor_state_change @ L13
// expect: native-ok
// mode: c23; platform: linux
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: 0074 item 18, the preprocessor channel (Audit G2 finding 3): glibc's regex.h defines `__REPB_PREFIX(name)` as `__##name` (in C, without `__USE_GNU`), so the program writes only the piece `COUNTER__` and the macro pastes `__` before it into `__COUNTER__`: a system macro that pastes its argument onto an identifier piece of a target is refused by name at its uses. C only: in C++ the front end defines `_GNU_SOURCE`, the macro is the identity, and `COUNTER__` is an undefined name (refused by EDG for another reason). Linux only: glibc's header
// Pre-registered from Audit G2 (auditor-report-4.md, probes audit-g2/d03_regex_paste.c), before any run (the fix build g3 does not exist yet): `cerastes-preprocessor_state_change` at the line the fix will report, the macro use's line or the token's line in the own file; the edg-backend confirms the lines and a hand correction is possible (question 160) | CORRECTED (question 160): the build reports one error per target, not one per use (one expect line, so the header is one line shorter); on g3 it reported at the use in real code (L14), and since g4b, following Audit G3's should-fix 2(b), at the earliest own-file place, the first use of `__REPB_PREFIX` (the ghost initializer, L13)
#include <cerastes.h>
#include <regex.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = __REPB_PREFIX(COUNTER__));  // <- here
  int x = __REPB_PREFIX(COUNTER__);  // <- here2
  return x;
}
