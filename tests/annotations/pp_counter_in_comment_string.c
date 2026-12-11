// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 18, the preprocessor channel (the twin that must NOT be refused): `__COUNTER__` inside a line comment, a block comment and a string literal (the unused macro DOC) is no identifier: the program verifies, with a ghost local and a `check` beside it. The twin of negative/pp_counter_*.c
// Pre-registered from record 0074 item 18's new paragraph, before any run: verifies in both modes (the rule reads tokens, not text)
#include <cerastes.h>

// The word __COUNTER__ in a line comment is not the identifier.
/* Nor in a block comment: __COUNTER__ __COUNTER__ */
#define DOC "uses __COUNTER__ to number things"

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  CERASTES_GHOST(int g = 0);
  CERASTES_CHECK(g == 0);
  return 1;
}
