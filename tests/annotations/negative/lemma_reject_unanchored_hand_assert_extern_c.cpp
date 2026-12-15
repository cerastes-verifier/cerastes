// expect: rejected cerastes-ghost @ L10
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 13 rule R10: a hand-written `static_assert(true, "cerastes lemma");`, then `extern "C"` and the raw attribute (the edg-backend's t3c.cpp), is refused (`ghost`, at the lemma's line): the static assertion stands at its own position and its tokens are not the anchor's. `lemma_dbl_twice.c` is the must-verify control (a lemma written `CERASTES_LEMMA(...)`). Not native-ok (the raw attribute is unknown to the ordinary compilers)
// Pre-registered from record 0074 item 13 ("Superseded in session 5": the owner's answer to the handoff's question 1, 2026-12-15, option (a)) and the edg-backend's probe `build/m4.5f3/s5/edg-backend-report-2.md` (rule R10), before any run (the frozen build `frozen/a` does not exist yet): one rejection `cerastes-ghost` at the marked line (t3c.cpp: no static assertion at the attribute's position; the lemma sits at file scope under a linkage specification of one declaration). UNSURE: whether the existing `extern "C"` refusal (`lemma_reject_extern_c_block.cpp`, a lemma inside a block) also fires for this single-declaration form: it would be one more line at the same position, merged by the driver (rows of one text print once) only if the texts agree; a first-run correction with the reason if the count differs
#include <cerastes.h>

static_assert(true, "cerastes lemma");

extern "C" [[cerastes::ghost(void lem(int n)  // <- here
    [[cerastes::requires(0 <= n && n < 1000)]]
    [[cerastes::ensures(n < 1001)]]
{
})]];

int keep(int x)
{
  return x;
}
