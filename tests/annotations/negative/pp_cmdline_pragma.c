// expect: rejected cerastes-preprocessor_state_change @ L15
// expect: rejected cerastes-preprocessor_state_change @ L16
// expect: rejected cerastes-preprocessor_state_change @ L18
// expect: rejected cerastes-preprocessor_state_change @ L19
// expect: rejected cerastes-preprocessor_state_change @ L26
// expect: rejected cerastes-preprocessor_state_change @ L29
// expect: native-ok
// mode: c23, c++20
// verify-options: '-DPUSH=_Pragma("push_macro(\"N\")")' '-DPOP=_Pragma("pop_macro(\"N\")")'
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: 0074 item 18, the preprocessor channel (Audit G2 finding 1): two macros from the command line carry `_Pragma("push_macro(...)")` and its `pop_macro` into two ghost initializers around a real `#define N 2` (the quoting of `// verify-options:` keeps each value one word). Refused at each use
// Pre-registered from Audit G2 (auditor-report-4.md, probe audit-g2/d01b_cmdline_pragma.c), before any run (the fix build g3 does not exist yet): `cerastes-preprocessor_state_change` at the line of each use of the macro in the own file (the token is on the command line, not in a file); the edg-backend confirms the lines and a hand correction is possible (question 160). The native-ok compile gets no `-D`, so the test defaults the macro with `#ifndef` | CORRECTED after g3 (question 160): the build refuses the name of a tainted macro wherever the program writes it, so the `#ifndef`/`#define` lines of PUSH and POP are reported too (edg-backend-p-report-2.md); six lines, the expect lines moved down by the four added header lines
#include <cerastes.h>

#ifndef PUSH
#define PUSH
#endif
#ifndef POP
#define POP
#endif
#define N 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = 0 PUSH);  // <- here
#undef N
#define N 2
  CERASTES_GHOST(int h = 0 POP);  // <- here2
  return N;
}
