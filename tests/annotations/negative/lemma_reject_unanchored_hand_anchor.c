// expect: rejected cerastes-ghost @ L8
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 13 rule R10: the header's own `CERASTES_LEMMA_ANCHOR_` written by hand before the raw attribute is refused (`ghost`, at the lemma's line): the static assertion it expands to has its origin in the anchor's text, but sits at the anchor token's own column, not at the attribute's position (the edg-backend's t4.c and t4.cpp: attribute at column 47 or 26, assertion at column 1), and the attribute's own token does not originate in `CERASTES_LEMMA`'s text. `lemma_dbl_twice.c` is the must-verify control (a lemma written `CERASTES_LEMMA(...)`). Not native-ok (the raw attribute is unknown to the ordinary compilers)
// Pre-registered from record 0074 item 13 ("Superseded in session 5": the owner's answer to the handoff's question 1, 2026-12-15, option (a)) and the edg-backend's probe `build/m4.5f3/s5/edg-backend-report-2.md` (rule R10), before any run (the frozen build `frozen/a` does not exist yet): one rejection `cerastes-ghost` at the marked line, in both modes (t4.c, t4.cpp; the anchor and the attribute stand on the lemma's line)
#include <cerastes.h>

CERASTES_LEMMA_ANCHOR_ [[cerastes::ghost(void lem(int n)  // <- here
    [[cerastes::requires(0 <= n && n < 1000)]]
    [[cerastes::ensures(n < 1001)]]
{
})]];

int keep(int x)
{
  return x;
}
