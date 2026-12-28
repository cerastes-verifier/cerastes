// expect: rejected cerastes-preprocessor_state_change @ L10
// expect: rejected cerastes-preprocessor_state_change @ L18
// expect: rejected cerastes-preprocessor_state_change @ L22
// mode: c++20
// twin: tests/annotations/pp_paste_ident_outer_harmless.c
// verify-options: --stdlib=libc++
// Pins: 0074 item 18, the preprocessor channel (Audit G7 finding 1, probe audit-g7/y03_lone_quote_verify.cpp; the owner's Q-s4-1): a lone `'` at a line's end as the LEFT operand of a three-operand paste whose middle argument is empty (`CAT3('`, then `, , "' _LIBCPP_PUSH_MACROS Q \" ")`): EDG records no paste for the right operand (no invalid-paste error) and lexes the joined text again, so the ordinary string becomes the character literal `'"'` and live tokens, here libc++'s `_LIBCPP_PUSH_MACROS`; the wrong C++20 program verified on session 3's build (g++ and clang++ build `return 2`), another compiler refuses the lone quote (no native-ok). Two causes, each a rule of its own, reported at its own place: the `## b ##` site (the `#define CAT3` line) and each unterminated `'` (the two ghost initializers). Pre-registered from Audit G7 (auditor-report-10.md, finding 1) and the owner's decision Q-s4-1 (2026-12-14), before any run on r7 (the fix build does not exist yet): `cerastes-preprocessor_state_change` at the `#define CAT3` line (the parameter `b` between two pastes with parameter outer operands) and at each of the two lines that end in the lone `'` (the unterminated literal); UNSURE [I]: the build may report a line twice, or a libc++ macro the program reaches may add a rule-A site; the edg-backend confirms the lines on r7 and a hand correction is possible (question 160). Tied to libc++ (record 0083 item 9): the pasted text names libc++'s `_LIBCPP_PUSH_MACROS`.
#include <cerastes.h>
#include <utility>
#define CAT3(a,b,c) a ## b ## c
#define F2(x, e) x ## e )
#define Q EAT(
#define EAT(...)
#define min 1
int f()
    CERASTES_ENSURES(r, r == 1)
{
    CERASTES_GHOST(int g = 0 + F2(CAT3('
, , "' _LIBCPP_PUSH_MACROS Q \" "), ));
#undef min
#define min 2
    CERASTES_GHOST(int h = 0 + F2(CAT3('
, , "' _LIBCPP_POP_MACROS Q \" "), ));
    return min;
}
