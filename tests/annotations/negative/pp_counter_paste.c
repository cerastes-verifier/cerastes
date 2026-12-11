// expect: rejected cerastes-preprocessor_state_change @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_counter_in_comment_string.c
// Pins: 0074 item 18, widening 1 (token pasting): `CAT(__COUN, TER__)` spells `__COUNTER__` without the token being written in any file; the identifiers of the program that are pieces of the name (`__COUN`, `TER__`) spell it: refused at the first piece (attack paste_counter)
// Pre-registered from record 0074 item 18's paragraph "The preprocessor channel" ("As built", the three fail-closed widenings; the edg-backend's attack files, edg-backend-p/attack/*, expected lines in attack.py), before any run on g2: one rejection `cerastes-preprocessor_state_change` at the marked line
#include <cerastes.h>

#define CAT(a, b) a##b

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = CAT(__COUN, TER__));  // <- here
  int x = 1;
  return x;
}
