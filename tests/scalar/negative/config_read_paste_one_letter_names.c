// expect: rejected cerastes-config_macro_read @ L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/scalar/config_no_paste_one_letter_names.c
// Pins: the listed limit of the formed-name route (record 0011 item 4, "Fail closed"; questions 667 and 672, Audit A's B1): the program has a pasting macro of its own (`CAT`), so a paste is reachable, and the pool then counts any concatenation of the program's identifiers: `u`, `n`, `i`, `x` make `unix` and `l`, `i`, `n`, `u`, `x` make `linux`, though `CAT` is used only on `1` and `0` and nothing forms either name. Refused though both builds read the same program; the twin is the same locals and parameters with no paste anywhere, which verifies. A false alarm kept on purpose (the pool does not follow which tokens a paste can join); lifting it is M8's. Moved here from tests/scalar/ (a must-verify when the pool was unconditional) in session 10, before its first run on c5
// Pre-registered from record 0011 item 4 (the c5 build: the formed-name route only when a paste can happen; `linux` and `unix` are targets again), before any run on c5: one error, route (b), at the earliest place in a verified file that supplies a piece of a formed name. My reading: the pieces of `unix` are `u` and `n` (both on L10, the parameters) then `i` (L14) and `x` (L15); the pieces of `linux` add `l` (L16); the earliest is L10, and both names report at L10, so one error (a line is reported once). UNSURE only if c5 counts a piece differently (the directive words, `CAT`'s parameters); the test-mutator confirms the line on c5 (question 160)
#include <cerastes.h>
#define CAT(a, b) a##b

int f(int u, int n)
    CERASTES_REQUIRES(0 <= u && u < 100 && 0 <= n && n < 100)
    CERASTES_ENSURES(r, r == u + n + 10)
{
  int i = u;
  int x = n;
  int l = CAT(1, 0);
  return i + x + l;
}
