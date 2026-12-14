// expect: rejected cerastes-preprocessor_state_change @ L8
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_paste_ident_outer_harmless.c
// Pins: 0074 item 18, the preprocessor channel (Audit G7 finding 1, the orchestrator's probe p3_formed.c; the owner's Q-s4-1): no unterminated literal is written in the file: `CAT3(0x1, , 'a')` joins `0x1` and `'a'` into the pp-number `0x1'a` and a stray `'` (an unchecked paste), and `PASS` pastes that stray quote onto the string `"x' N \" "`, which the front end lexes again as the character literal `'"x'`, live `N` and a string: the guard against unterminated literals sees nothing here, so only the `## b ##` rule can refuse it, at the `#define CAT3` line; gcc and clang accept the program (the ghost initializer is empty for them, so `CAT3` never expands and the invalid paste of `0x1'a'` is never made: the test is native-ok)
// Pre-registered from the owner's decision Q-s4-1 (2026-12-14) and Audit G7 finding 1's fix (a), before any run on r7 (the fix build does not exist yet): one `cerastes-preprocessor_state_change` at the `#define CAT3` line (the refusal of `## p ##` is the only rule that can fire: no unterminated literal is written); UNSURE [I]: whether the stray quote formed by the paste draws a second report from the scan's read of the character literal `'a'`: none is expected
#include <cerastes.h>
#define CAT3(a,b,c) a ## b ## c
#define VIA(...) EAT(__VA_ARGS__)
#define EAT(...)
#define LQ CAT3(0x1, , 'a')
#define PASS(x, s) CAT3(x, , s)
#define N 7
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
    CERASTES_GHOST(int g = 0 VIA(PASS(LQ, "x' N \" ")));
    return 1;
}
