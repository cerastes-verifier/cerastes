// expect: rejected cerastes-preprocessor_state_change @ L10
// expect: rejected cerastes-preprocessor_state_change @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: 0074 item 18, widening 1: three pieces (`__COU`, `NT`, `ER__`) pasted into `__COUNTER__` inside a `CERASTES_CHECK`: refused at the first piece (attack paste_three) | Q-s4-1 (owner, 2026-12-14): the macro `CAT3(a, b, c) a##b##c` is itself refused now (a parameter between two pastes with parameter outer operands), so the file gains one rejection at the `#define CAT3` line (the marked line moves from L14 to L15 with the new expect line); the `__COUNTER__` formation is still refused at the marked line
// Pre-registered from record 0074 item 18's paragraph "The preprocessor channel" ("As built", the three fail-closed widenings; the edg-backend's attack files, edg-backend-p/attack/*, expected lines in attack.py), before any run on g2: one rejection `cerastes-preprocessor_state_change` at the marked line | RE-EXPECTED by the owner's decision Q-s4-1 (2026-12-14), before any run on r7 (the fix build does not exist yet): a second `cerastes-preprocessor_state_change` at the `#define CAT3` line (L10) beside the one at the marked line (now L15); the edg-backend confirms on r7
#include <cerastes.h>

#define CAT3(a, b, c) a##b##c

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_CHECK(CAT3(__COU, NT, ER__) == 0);  // <- here
  return 1;
}
