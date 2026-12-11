// expect: rejected cerastes-preprocessor_state_change @ L14
// mode: c23
// verify-options: -DXYZW=__COUNTER__
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: 0074 item 18, the preprocessor channel (Audit G3 finding 1): the name of a COMMAND-LINE macro formed by pasting: `-DXYZW=__COUNTER__` (through `// verify-options:`) and the program writes only `CAT(XY, ZW)` in a ghost initializer and in real code: refused at the first use. No native-ok: the native compile gets no `-D`, and defaulting `XYZW` with `#ifndef` would write its name, a different refusal (pp_cmdline_counter.c)
// Pre-registered from Audit G3 (auditor-report-6.md, finding 1, probe audit-g3/p02_paste_name_cmdline.c), before any run (the fix build g4 does not exist yet): one `cerastes-preprocessor_state_change` at the first own-file line that contributes to the formed name (the first use of the pasting macro; the edg-backend confirms the line on g4, and a hand correction is possible, question 160)
#include <cerastes.h>

#define CAT(a, b) a##b

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = CAT(XY, ZW));  // <- here
  int x = CAT(XY, ZW);
  return x;
}
