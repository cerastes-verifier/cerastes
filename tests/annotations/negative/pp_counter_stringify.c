// expect: rejected cerastes-preprocessor_state_change @ L11
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: 0074 item 18: `__COUNTER__` as the argument of a stringizing macro is a token of the file, not expanded, and refused all the same (fail closed: the rule is the identifier, not its expansion; attack stringify_is_token)
// Pre-registered from record 0074 item 18's paragraph "The preprocessor channel" ("As built", the three fail-closed widenings; the edg-backend's attack files, edg-backend-p/attack/*, expected lines in attack.py), before any run on g2: one rejection `cerastes-preprocessor_state_change` at the marked line
#include <cerastes.h>

#define STR(x) #x

const char* name = STR(__COUNTER__);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
