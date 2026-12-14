// expect: rejected cerastes-preprocessor_state_change @ L8
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_paste_ident_outer_harmless.c
// Pins: 0074 item 18, the preprocessor channel (the owner's Q-s4-1; an over-refusal pin, fail closed): the macro `CAT3` is defined in an own file and never used: the program holds `a ## b ## c` with all three operands parameters, so the file is refused at the definition although nothing expands it (the rule reads the own files, not only what is reached). Refused at `b`; gcc and clang accept the program (the test is native-ok)
// Pre-registered from the owner's decision Q-s4-1 (2026-12-14), before any run on r7 (the fix build does not exist yet): one `cerastes-preprocessor_state_change` at the `#define CAT3` line (the parameter token `b`)
#include <cerastes.h>
#define CAT3(a, b, c) a ## b ## c
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
