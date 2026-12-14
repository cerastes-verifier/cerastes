// expect: rejected cerastes-preprocessor_state_change @ L8
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_paste_ident_outer_harmless.c
// Pins: 0074 item 18, the preprocessor channel (the owner's Q-s4-1): `a ## b ## post` with the LEFT outer operand a parameter and the right one an identifier is refused: the exception holds only when BOTH outer operands are identifiers written in the replacement list (with `a` empty the paste onto `post` is unchecked and the joined text is lexed again whatever `a` ends in). Refused at `b`, the parameter between the two pastes; gcc and clang accept the program (the test is native-ok)
// Pre-registered from the owner's decision Q-s4-1 (2026-12-14), before any run on r7 (the fix build does not exist yet): one `cerastes-preprocessor_state_change` at the `#define MK` line (the parameter token `b`)
#include <cerastes.h>
#define MK(a, b) a ## b ## post
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
    int MK(pre, _) = 1;
    return pre_post;
}
