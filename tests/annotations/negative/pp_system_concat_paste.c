// expect: rejected cerastes-preprocessor_state_change @ L13
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: 0074 item 18, widening 1 through a SYSTEM macro: glibc's `__CONCAT(a, b)` pastes `__COUN` and `TER__` into `__COUNTER__`: refused at the first piece (attack system_concat_paste)
// Pre-registered from record 0074 item 18's paragraph "The preprocessor channel" ("As built", the three fail-closed widenings; the edg-backend's attack files, edg-backend-p/attack/*, expected lines in attack.py), before any run on g2: one rejection `cerastes-preprocessor_state_change` at the marked line
#include <cerastes.h>
#include <stdio.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = __CONCAT(__COUN, TER__));  // <- here
  return 1;
}
