// expect: rejected cerastes-ghost @ L10
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 13 rule R10 (the C++ spelling of `lemma_reject_unanchored_define_static_assert.c`): a program that redefines `static_assert` as a macro before `CERASTES_LEMMA(G)` gets a static assertion whose tokens originate in the program's own `#define`, so condition (ii) of the rule refuses the lemma (`ghost`, at the lemma's line). `lemma_dbl_twice.c` is the must-verify control (a lemma written `CERASTES_LEMMA(...)`). Not native-ok (not measured)
// Pre-registered from record 0074 item 13 ("Superseded in session 5": the owner's answer to the handoff's question 1, 2026-12-15, option (a)) and the edg-backend's probe `build/m4.5f3/s5/edg-backend-report-2.md` (rule R10), before any run (the frozen build `frozen/a` does not exist yet): one rejection `cerastes-ghost` at the marked line. UNSURE: the edg-backend measured this form in C only (s3.c); in C++ `static_assert` is a keyword and the front end may refuse the `#define` itself or read it differently: the edg-backend's report 3 states the measured C++ outcome, and the first run may correct the verdict with the reason written here (question 160)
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
