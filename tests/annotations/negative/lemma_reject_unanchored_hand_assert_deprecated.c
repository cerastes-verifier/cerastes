// expect: rejected cerastes-ghost @ L14
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 13 rule R10: a hand-written `static_assert` of a true constant (spelled as the header's anchor: `true` with the string "cerastes lemma" in C++, `1` in C23), then `[[deprecated]]` and the raw attribute, is refused (`ghost`, at the lemma's line): the static assertion is its own declaration at its own position, not at the attribute's, and its tokens do not originate in `CERASTES_LEMMA_ANCHOR_`'s text (the check is measured, not read off the text). `lemma_dbl_twice.c` is the must-verify control (a lemma written `CERASTES_LEMMA(...)`). Not native-ok (the raw attribute is unknown to the ordinary compilers)
// Pre-registered from record 0074 item 13 ("Superseded in session 5": the owner's answer to the handoff's question 1, 2026-12-15, option (a)) and the edg-backend's probe `build/m4.5f3/s5/edg-backend-report-2.md` (rule R10), before any run (the frozen build `frozen/a` does not exist yet): one rejection `cerastes-ghost` at the marked line, in both modes (the edg-backend's t3.c, t3.cpp, t3b.cpp and t3d.c: no static assertion at the attribute's position, attribute origin the file). UNSURE: whether EDG accepts the prefixed form in the mode the edg-backend did not measure (t3b.cpp measured `__extension__` in C++, t3d.c `[[deprecated]]` in C23); a first-run correction of the verdict, with the reason, if it is a front-end error there
#include <cerastes.h>

#ifdef __cplusplus
static_assert(true, "cerastes lemma");
#else
static_assert(1, "cerastes lemma");
#endif

[[deprecated]] [[cerastes::ghost(void lem(int n)  // <- here
    [[cerastes::requires(0 <= n && n < 1000)]]
    [[cerastes::ensures(n < 1001)]]
{
})]];

int keep(int x)
{
  return x;
}
