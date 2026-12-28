// expect: rejected cerastes-preprocessor_state_change @ L12
// mode: c++20
// twin: tests/annotations/pp_pragma_in_comment_string.c
// verify-options: --stdlib=libc++
// Pins: 0074 item 18, widening 2: libc++'s `_LIBCPP_PUSH_MACROS` is `_Pragma("push_macro(...)")` (the pinned C++ headers define it): refused by name where the program writes it. No native-ok: under libstdc++ the macro is undefined, so g++ would not compile it
// Pre-registered from record 0074 item 18's paragraph "The preprocessor channel" ("As built", the three fail-closed widenings; the edg-backend's attack files, edg-backend-p/attack/*, expected lines in attack.py), before any run on g2: one rejection `cerastes-preprocessor_state_change` at the marked line. Tied to libc++ (record 0083 item 9): `_LIBCPP_PUSH_MACROS` is libc++'s.
#include <cerastes.h>
#include <cstdlib>
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  _LIBCPP_PUSH_MACROS  // <- here
  return 1;
}
