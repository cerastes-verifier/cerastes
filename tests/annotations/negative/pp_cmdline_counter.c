// expect: rejected cerastes-preprocessor_state_change @ L13
// expect: rejected cerastes-preprocessor_state_change @ L14
// expect: rejected cerastes-preprocessor_state_change @ L20
// expect: rejected cerastes-preprocessor_state_change @ L21
// expect: native-ok
// mode: c23, c++20
// verify-options: -DCTR=__COUNTER__
// twin: tests/annotations/pp_cmdline_plain.c
// Pins: 0074 item 18, the preprocessor channel (Audit G2 finding 1): a macro from the command line (`-DCTR=__COUNTER__`, through `// verify-options:`) carries `__COUNTER__` into an annotation: another compiler erases the ghost statement, so `CTR` in real code is 0 there and 1 under cerastes. Refused at each use of `CTR`
// Pre-registered from Audit G2 (auditor-report-4.md, probe audit-g2/d01_cmdline.c), before any run (the fix build g3 does not exist yet): `cerastes-preprocessor_state_change` at the line of each use of the macro in the own file (the token is on the command line, not in a file); the edg-backend confirms the lines and a hand correction is possible (question 160). The native-ok compile gets no `-D`, so the test defaults the macro with `#ifndef` | CORRECTED after g3 (question 160): the build refuses the name of a tainted macro wherever the program writes it, so the `#ifndef CTR` and `#define CTR 0` lines are reported too (edg-backend-p-report-2.md; the record's "anywhere"); four lines, the expect lines moved down by the two added header lines
#include <cerastes.h>

#ifndef CTR
#define CTR 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = CTR);  // <- here
  int x = CTR;  // <- here2
  return x;
}
