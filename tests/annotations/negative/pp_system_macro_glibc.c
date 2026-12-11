// expect: rejected cerastes-preprocessor_state_change @ L13
// expect: native-ok
// mode: c23, c++20; platform: linux
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: 0074 item 18, widening 2 (a system macro whose expansion reaches `_Pragma`): glibc's `__glibc_macro_warning1(message)` is `_Pragma (#message)`, so an arbitrary pragma string (here `push_macro`) reaches the front end: refused by name where the program writes the macro (attack tainted_system). Platform: linux only (decision 0031, tests/README.md): the test relies on glibc's `__glibc_macro_warning1` (Apple's headers have no such macro, so the program would not compile there); on another platform it is reported as skipped
// Pre-registered from record 0074 item 18's paragraph "The preprocessor channel" ("As built", the three fail-closed widenings; the edg-backend's attack files, edg-backend-p/attack/*, expected lines in attack.py), before any run on g2: one rejection `cerastes-preprocessor_state_change` at the marked line
#include <cerastes.h>
#include <stdio.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  __glibc_macro_warning1(push_macro("N"))  // <- here
  return 1;
}
