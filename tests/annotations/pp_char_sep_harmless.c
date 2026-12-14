// expect: rejected cerastes-preprocessor_state_change @ L7
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 18, the preprocessor channel, Q-s4-1 (owner, 2026-12-14: re-expected from `verified` to `rejected`; the owner approved the change). A harmless character literal in a three-operand paste macro, `CAT3(L, , 'a')` (`L` pasted onto `'a'` forms the one token `L'a'`, no invalid paste, nothing hidden), is now an over-refusal pin, fail closed: the macro `CAT3(a,b,c) a ## b ## c` holds a parameter `b` between two pastes with parameter outer operands, so the empty-middle paste is one the front end does not check (record 0074 item 18; Audit G7 finding 1) and the rule refuses it without telling this use from a hidden one. Refused at the parameter `b` of the `#define CAT3` line; gcc and clang accept the program (native-ok). The program verified before Q-s4-1 (session 3's builds). The must-verify control with identifier outer operands is pp_paste_ident_outer_harmless.c; the must-fail twins are negative/pp_char_sep_relex.c and .cpp (the same macros, a character literal that holds a `_Pragma`)
// Pre-registered from Audit G6 (auditor-report-9.md, the route x01) as `verified`, and re-expected by the owner's decision Q-s4-1 (2026-12-14), before any run on r7 (the fix build does not exist yet): one `cerastes-preprocessor_state_change` at the `#define CAT3` line (L7), none at the uses of `F` and `G`
#include <cerastes.h>
#define CAT3(a,b,c) a ## b ## c
#define F CAT3(L, , 'a')
#define G CAT3(L, , 'b')
#define Q EAT(
#define EAT(...)
#define N 1
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
    CERASTES_GHOST(int g = (F));
#undef N
#define N 2
    CERASTES_GHOST(int h = (G));
    return N;
}
