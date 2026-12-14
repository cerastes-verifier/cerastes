// expect: rejected cerastes-preprocessor_state_change @ L9
// expect: rejected cerastes-preprocessor_state_change @ L10
// expect: rejected cerastes-preprocessor_state_change @ L11
// mode: c++20
// twin: tests/annotations/pp_paste_ident_outer_harmless.c
// Pins: 0074 item 18, the preprocessor channel (Audit G6, probe audit-g6/x01_char_sep_relex.cpp): in `CAT3(0x1, , 'a _Pragma(...) Q \'x')` the paste of `0x1` onto the character literal `'a ...'` is an invalid paste that the front end lexes again: `0x1'a` is a pp-number with a digit separator, and the `_Pragma` that sat inside the character literal runs live around a real `#define N 2`; another compiler refuses the paste (no native-ok). Refused at the first own-file line that holds the hidden `_Pragma` (`#define F`) and at the second (`#define G`) | Q-s4-1 (owner, 2026-12-14): the macro `CAT3(a,b,c) a ## b ## c` is itself refused now (a parameter between two pastes with parameter outer operands), so the file gains one rejection at the `#define CAT3` line; the twin moved from pp_char_sep_harmless.c (now itself a `rejected` test: a twin must be a positive test) to pp_paste_ident_outer_harmless.c
// Pre-registered from Audit G6 (auditor-report-9.md, the route x01), before any run on g7 (the fix build does not exist yet): one `cerastes-preprocessor_state_change` at each of the two `#define` lines; UNSURE [I]: the fix may report a line twice (two rules, as pp_vaopt_raw_pragma.cpp) or only the first line; the edg-backend confirms the lines on g7 and a hand correction is possible (question 160) | RE-EXPECTED by the owner's decision Q-s4-1 (2026-12-14), before any run on r7 (the fix build does not exist yet): one more `cerastes-preprocessor_state_change`, at the `#define CAT3` line; the header grew by one line (the new expect line), so the lines read L9 (`#define CAT3`), L10 (`#define F`) and L11 (`#define G`); the edg-backend confirms on r7
#include <cerastes.h>
#define CAT3(a,b,c) a ## b ## c
#define F CAT3(0x1, , 'a _Pragma("push_macro(\"N\")") Q \'x') )
#define G CAT3(0x1, , 'a _Pragma("pop_macro(\"N\")") Q \'x') )
#define Q EAT(
#define EAT(...)
#define N 1
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
    CERASTES_GHOST(int g = (F));
#undef N
#define N 2
    CERASTES_GHOST(int h = (G));
    return N;
}
