// expect: rejected cerastes-preprocessor_state_change @ L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: 0074 item 18, widening 3: `__COUNTER__` inside a skipped `#if 0` group is refused too (the rule is the identifier anywhere in the program's own files: the scan does not evaluate conditionals)
// Pre-registered from record 0074 item 18's paragraph "The preprocessor channel" ("As built", the three fail-closed widenings; the edg-backend's attack files, edg-backend-p/attack/*, expected lines in attack.py), before any run on g2: one rejection `cerastes-preprocessor_state_change` at the marked line
#include <cerastes.h>

#if 0
int dead = __COUNTER__;  // <- here
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
