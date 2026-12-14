// expect: rejected cerastes-preprocessor_state_change @ L8
// expect: rejected cerastes-preprocessor_state_change @ L15
// mode: c23, c++20
// twin: tests/annotations/pp_paste_ident_outer_harmless.c
// Pins: 0074 item 18, the preprocessor channel (Audit G7 finding 1, the orchestrator's probe p2a_nonlone.c; the owner's Q-s4-1): an unterminated `'ab` as the LEFT operand of a three-operand paste whose middle argument is empty: EDG records no paste for the right operand and lexes the joined text again, so the ordinary string that follows is re-split into live tokens (`'ab"x'` then live `N`; the ghost initializer here swallows the re-split tokens through `VIA`, so the program stays well-formed in the front end's parser). Two causes, each a rule of its own, reported at its own place: the `## b ##` site (the `#define CAT3` line) and the unterminated literal (the line that ends in it); another compiler refuses the unterminated literal (no native-ok)
// Pre-registered from the owner's decision Q-s4-1 (2026-12-14) and Audit G7 finding 1's fixes (a) and (b), before any run on r7 (the fix build does not exist yet): `cerastes-preprocessor_state_change` at the `#define CAT3` line and at the line of the ghost initializer that ends in an unterminated `'ab`; UNSURE [I]: the build may report a line twice; the edg-backend confirms the lines on r7 and a hand correction is possible (question 160)
#include <cerastes.h>
#define CAT3(a,b,c) a ## b ## c
#define VIA(...) EAT(__VA_ARGS__)
#define EAT(...)
#define N 7
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
    CERASTES_GHOST(int g = 0 VIA(CAT3('ab
, , "x' N \" ")));
    return 1;
}
