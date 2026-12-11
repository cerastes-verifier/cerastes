// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 18, the preprocessor channel (the twin that must NOT be refused): `_Pragma` inside a line comment, a block comment and a string literal (the unused macro DOC) is no operator: the program verifies. The twin of negative/pp_pragma_*.c
// Pre-registered from record 0074 item 18's new paragraph, before any run: verifies in both modes (the rule reads tokens, not text)
#include <cerastes.h>

// The word _Pragma in a line comment is not the operator: _Pragma("push_macro(x)").
/* Nor in a block comment: _Pragma("pop_macro(x)") */
#define DOC "a _Pragma(\"once\") written in a string"

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = 0);
  CERASTES_CHECK(g == 0);
  return 1;
}
