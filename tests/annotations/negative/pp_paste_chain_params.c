// expect: rejected cerastes-preprocessor_state_change @ L9
// expect: rejected cerastes-preprocessor_state_change @ L9
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_paste_ident_outer_harmless.c
// Pins: 0074 item 18, the preprocessor channel (the owner's Q-s4-1): a chain of two middle parameters, `pre ## p ## q ## post`: `p` has the parameter `q` on its right and `q` the parameter `p` on its left, so neither has an identifier written in the list on both sides: refused (a chain is read middle by middle; a middle with a parameter neighbour is refused). Refused at the `#define MK` line; gcc and clang accept the program (the test is native-ok)
// Pre-registered from the owner's decision Q-s4-1 (2026-12-14), before any run on r7 (the fix build does not exist yet): `cerastes-preprocessor_state_change` at the `#define MK` line, once for each middle parameter that has a parameter neighbour, that is TWICE (`p` and `q`), both on the one line; UNSURE [I]: the build may report the chain once; the edg-backend confirms on r7 and a hand correction is possible (question 160)
#include <cerastes.h>
#define MK(p, q) pre ## p ## q ## post
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
    int MK(_, _) = 1;
    return pre__post;
}
