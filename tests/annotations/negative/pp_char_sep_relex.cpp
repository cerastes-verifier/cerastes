// expect: rejected cerastes-preprocessor_state_change @ L9
// expect: rejected cerastes-preprocessor_state_change @ L10
// mode: c++20
// twin: tests/annotations/pp_char_sep_harmless.c
// Pins: 0074 item 18, the preprocessor channel (Audit G6, probe audit-g6/x01_char_sep_relex.cpp): in `CAT3(0x1, , 'a _Pragma(...) Q \'x')` the paste of `0x1` onto the character literal `'a ...'` is an invalid paste that the front end lexes again: `0x1'a` is a pp-number with a digit separator, and the `_Pragma` that sat inside the character literal runs live around a real `#define N 2`; another compiler refuses the paste (no native-ok). Refused at the first own-file line that holds the hidden `_Pragma` (`#define F`) and at the second (`#define G`)
// Pre-registered from Audit G6 (auditor-report-9.md, the route x01), before any run on g7 (the fix build does not exist yet): one `cerastes-preprocessor_state_change` at each of the two `#define` lines; UNSURE [I]: the fix may report a line twice (two rules, as pp_vaopt_raw_pragma.cpp) or only the first line; the edg-backend confirms the lines on g7 and a hand correction is possible (question 160)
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
