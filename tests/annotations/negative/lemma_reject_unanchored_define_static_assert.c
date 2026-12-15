// expect: rejected cerastes-ghost @ L10
// mode: c23
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 13 rule R10: a program that redefines `static_assert` as a macro before `CERASTES_LEMMA(G)` gets a static assertion whose tokens originate in the program's own `#define`, not in the header's `CERASTES_LEMMA_ANCHOR_`, so condition (ii) of the rule (the anchor is a measured fact, not a property of the header's text) refuses the lemma (`ghost`, at the lemma's line). The attribute's own token is the header's, so only the corroboration refuses it. `lemma_dbl_twice.c` is the must-verify control (a lemma written `CERASTES_LEMMA(...)`). Not native-ok (the macro adds a declaration, `int zz;`, whose use the ordinary compilers read differently; not measured)
// Pre-registered from record 0074 item 13 ("Superseded in session 5": the owner's answer to the handoff's question 1, 2026-12-15, option (a)) and the edg-backend's probe `build/m4.5f3/s5/edg-backend-report-2.md` (rule R10), before any run (the frozen build `frozen/a` does not exist yet): one rejection `cerastes-ghost` at the marked line (the edg-backend's s3.c: refused by the static-assertion check). UNSURE: nothing else in the program reports (the `#define` of a keyword name is not itself refused by the preprocessor rules: s3.c reached the lemma refusal in the edg-backend's measure)
#include <cerastes.h>

#define static_assert(c, m) int zz; static_assert(c, m)

CERASTES_LEMMA(void lem(int n)  // <- here
    CERASTES_REQUIRES(0 <= n && n < 1000)
    CERASTES_ENSURES(n < 1001)
{
})

int keep(int x)
{
  return x;
}
