// expect: rejected cerastes-preprocessor_state_change @ L11
// mode: c23, c++20
// twin: tests/annotations/pp_paste_ident_outer_harmless.c
// Pins: 0074 item 18, the preprocessor channel (the owner's Q-s4-1, Audit G7 finding 1's fix (b); the probe p2a_nonlone.c without its pastes): an unterminated `'ab` at a line's end in an own file, inside a macro argument, with no `##` anywhere: nothing is re-split (the guard's own pin: with the `## b ##` rule alone this program would verify). Refused at the line that ends in the unterminated literal; another compiler refuses it (no native-ok)
// Pre-registered from the owner's decision Q-s4-1 (2026-12-14), before any run on r7 (the fix build does not exist yet): one `cerastes-preprocessor_state_change` at the line that ends in an unterminated `'ab`
#include <cerastes.h>
#define EAT(...)
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
    CERASTES_GHOST(int g = 0 EAT('ab
, 1));
    return 1;
}
