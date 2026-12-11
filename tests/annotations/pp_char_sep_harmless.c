// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 18, the preprocessor channel (over-refusal check, Audit G6): a harmless character literal in a three-operand paste macro, `CAT3(L, , 'a')` (`L` pasted onto `'a'` forms the one token `L'a'`, no invalid paste, nothing hidden), is no refusal: the program verifies in both modes and gcc and clang accept it. The must-fail twins are negative/pp_char_sep_relex.c and .cpp (the same macros, a character literal that holds a `_Pragma`)
// Pre-registered from Audit G6 (auditor-report-9.md, the route x01), before any run on g7: verifies in both modes (the form verified on g6, probe test-mutator-g6/p/h_L.c)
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
