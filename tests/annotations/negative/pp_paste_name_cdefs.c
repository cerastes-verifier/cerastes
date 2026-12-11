// expect: rejected cerastes-preprocessor_state_change @ L16
// expect: native-ok
// mode: c23, c++20; platform: linux
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: 0074 item 18, the preprocessor channel (Audit G3 finding 1): the NAME of a tainted system macro formed by pasting: the program writes `CAT(__glibc_macro_, warning1)`, neither piece a piece of `_Pragma`, and the front end expands the pasted `__glibc_macro_warning1` (`_Pragma (#message)`) around a real `#define N 2`: refused at the first own-file line that contributes to the name Platform: linux only (decision 0031, tests/README.md): the test relies on glibc's `<sys/cdefs.h>` and its `__glibc_macro_warning1` (Apple's headers have neither, so the program would not compile there); on another platform it is reported as skipped
// Pre-registered from Audit G3 (auditor-report-6.md, finding 1, probe audit-g3/p01_paste_name_cdefs.c), before any run (the fix build g4 does not exist yet): one `cerastes-preprocessor_state_change` at the first own-file line that contributes to the formed name (the first use of the pasting macro; the edg-backend confirms the line on g4, and a hand correction is possible, question 160)
#include <cerastes.h>
#include <sys/cdefs.h>

#define CAT(a, b) a##b
#define N 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = 0 CAT(__glibc_macro_, warning1)(push_macro("N")));  // <- here
#undef N
#define N 2
  CERASTES_GHOST(int h = 0 CAT(__glibc_macro_, warning1)(pop_macro("N")));
  return N;
}
