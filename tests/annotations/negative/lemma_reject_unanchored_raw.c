// expect: rejected cerastes-ghost @ L8
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 13 rule R10: the raw spelling of a lemma, `[[cerastes::ghost(G)]];` at file scope with no `CERASTES_LEMMA`, is refused (`ghost`, at the lemma's line): no anchor stands before its attribute, so a token written before it would bind to the attribute-declaration for cerastes and to the next real declaration for another compiler. `lemma_dbl_twice.c` is the must-verify control (a lemma written `CERASTES_LEMMA(...)`). Not native-ok: the raw attributes are unknown scoped attributes to the ordinary compilers (a warning, an error under -Werror)
// Pre-registered from record 0074 item 13 ("Superseded in session 5": the owner's answer to the handoff's question 1, 2026-12-15, option (a)) and the edg-backend's probe `build/m4.5f3/s5/edg-backend-report-2.md` (rule R10), before any run (the frozen build `frozen/a` does not exist yet): one rejection `cerastes-ghost` at the marked line, in both modes (the edg-backend's t1.c and t1.cpp: the attribute's origin is the file itself, not the header's `CERASTES_LEMMA` text; the lemma is not called, so no second diagnostic)
#include <cerastes.h>

[[cerastes::ghost(void lem(int n)  // <- here
    [[cerastes::requires(0 <= n && n < 1000)]]
    [[cerastes::ensures(n < 1001)]]
{
})]];

int keep(int x)
{
  return x;
}
