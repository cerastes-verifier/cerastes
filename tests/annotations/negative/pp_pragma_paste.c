// expect: rejected cerastes-preprocessor_state_change @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: 0074 item 18, widening 1: `CAT(_Pra, gma)(...)` spells the operator `_Pragma` by pasting (the front end expands it; gcc and clang too): refused at the first piece `_Pra` (attack paste_pragma)
// Pre-registered from record 0074 item 18's paragraph "The preprocessor channel" ("As built", the three fail-closed widenings; the edg-backend's attack files, edg-backend-p/attack/*, expected lines in attack.py), before any run on g2: one rejection `cerastes-preprocessor_state_change` at the marked line
#include <cerastes.h>
#define N 1

#define CAT(a, b) a##b

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CAT(_Pra, gma)("push_macro(\"N\")")  // <- here
  return N;
}
