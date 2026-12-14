// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 18, the preprocessor channel, Q-s4-1 (the owner's rule of 2026-12-14; the over-refusal control that must NOT be refused): a function-like macro whose replacement list holds `## p ##` with an identifier written in the list on each side of `p` (`pre ## b ## post`, the same through a second macro, `pre ## p ## mid ## post`, and `pre %:%: b %:%: tail`) is no refusal, and neither are a character literal holding a double quote and a string holding an apostrophe: the program verifies in both modes and gcc and clang accept it. The twin of negative/pp_paste_middle_param_outer.c, pp_paste_middle_literal_outer.c, pp_paste_middle_digraph.c, pp_paste_chain_params.c, pp_paste_middle_unused.c, pp_system_paste_middle.c and of the lone-quote and formed-quote pins (pp_*quote*.c*)
// Pre-registered from record 0074 item 18 and the owner's decision Q-s4-1 (2026-12-14), before any run on r7: verifies in both modes (EDG checks the pastes when the middle argument is not empty; with it empty the two identifiers join into one identifier, which the fixpoint's pool already covers; the exception of the rule; the existing glibc uses `__ ## f ## _alias` and `__ ## function ## ieee128` are this shape)
#include <cerastes.h>

// Identifier outer operands: with `b` empty the joined text of two identifiers is one identifier, with `b` not empty both
// pastes are checked. The idiom through a second macro, a chain whose middle parameter has identifiers on both sides, and
// the digraph spelling of the paste operator are no refusal.
#define MK(b) pre ## b ## post
#define OUTER(b) MK(b)
#define MK3(p) pre ## p ## mid ## post
#define MKD(b) pre %:%: b %:%: tail

// Literals that end where they start (a character literal holding a double quote; a string holding an apostrophe, unused)
// are no refusal either.
#define DQ '"'
#define APOS "it's"

int f(void)
    CERASTES_ENSURES(r, r == 10)
{
    int MK() = 1;
    int OUTER(_x) = 2;
    int MK3() = 4;
    int MKD() = 3;
    int c = DQ;
    return prepost + pre_xpost + premidpost + pretail + (c - 34);
}
