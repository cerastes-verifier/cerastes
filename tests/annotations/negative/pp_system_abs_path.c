// expect: rejected cerastes-preprocessor_state_change @ L15
// expect: rejected cerastes-preprocessor_state_change @ L18
// expect: native-ok
// mode: c23, c++20; platform: linux
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: 0074 item 18, the preprocessor channel (Audit G2 finding 2): a system header included by a QUOTED ABSOLUTE PATH (glibc's sys/cdefs.h by its real path) is under a system directory by path, so it is not an own file, but EDG does not flag it as a system header: its macro `__glibc_macro_warning1` (`_Pragma (#message)`) must still be refused by name at both uses (the control with `#include <sys/cdefs.h>` is pp_system_macro_glibc.c). Linux only: the path is glibc's; it is x86-64 Linux's multiarch path, `/usr/include/x86_64-linux-gnu/sys/cdefs.h`, the file Ubuntu's libc6-dev ships (CORRECTED after the CI container's run: the first form, `/usr/include/sys/cdefs.h`, exists only through a local symlink of the owner's workstation, not on ubuntu 26.04's container, where the include failed)
// Pre-registered from Audit G2 (auditor-report-4.md, probes audit-g2/d02_abs_cdefs.c), before any run (the fix build g3 does not exist yet): `cerastes-preprocessor_state_change` at the line the fix will report, the macro use's line or the token's line in the own file; the edg-backend confirms the lines and a hand correction is possible (question 160)
#include <cerastes.h>
#include "/usr/include/x86_64-linux-gnu/sys/cdefs.h"
#define N 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = 0 __glibc_macro_warning1(push_macro("N")));  // <- here
#undef N
#define N 2
  CERASTES_GHOST(int h = 0 __glibc_macro_warning1(pop_macro("N")));  // <- here2
  return N;
}
