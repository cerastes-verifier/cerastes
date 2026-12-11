// expect: rejected cerastes-preprocessor_state_change @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: 0074 item 18, widening 1: three pieces (`__COU`, `NT`, `ER__`) pasted into `__COUNTER__` inside a `CERASTES_CHECK`: refused at the first piece (attack paste_three)
// Pre-registered from record 0074 item 18's paragraph "The preprocessor channel" ("As built", the three fail-closed widenings; the edg-backend's attack files, edg-backend-p/attack/*, expected lines in attack.py), before any run on g2: one rejection `cerastes-preprocessor_state_change` at the marked line
#include <cerastes.h>

#define CAT3(a, b, c) a##b##c

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_CHECK(CAT3(__COU, NT, ER__) == 0);  // <- here
  return 1;
}
