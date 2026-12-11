// expect: rejected cerastes-preprocessor_state_change @ L15
// expect: native-ok
// mode: c23; platform: linux
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: 0074 item 18, the preprocessor channel (Audit G3 finding 1): the name of a system macro that itself pastes (glibc regex.h, C without `__USE_GNU`: `__REPB_PREFIX(name)` is `__##name`) formed by pasting: the program writes `CAT(__REPB_, PREFIX)(COUNTER__)`, so the `__` of the macro's list never meets the program's pieces unless the pasted name's list is taken in: refused at the first use. C only and Linux only, as pp_system_regex_paste.c
// Pre-registered from Audit G3 (auditor-report-6.md, finding 1, probe audit-g3/p03_paste_name_regex.c), before any run (the fix build g4 does not exist yet): one `cerastes-preprocessor_state_change` at the first own-file line that contributes to the formed name (the first use of the pasting macro; the edg-backend confirms the line on g4, and a hand correction is possible, question 160)
#include <cerastes.h>
#include <regex.h>

#define CAT(a, b) a##b

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = CAT(__REPB_, PREFIX)(COUNTER__));  // <- here
  int x = CAT(__REPB_, PREFIX)(COUNTER__);
  return x;
}
