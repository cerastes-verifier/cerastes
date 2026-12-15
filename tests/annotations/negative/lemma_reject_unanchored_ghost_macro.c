// expect: rejected cerastes-ghost @ L9
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 13 rule R10: `CERASTES_GHOST(G);` written at file scope is refused as a lemma spelling (`ghost`, at its line): its attribute's origin is `CERASTES_GHOST`'s replacement text, not `CERASTES_LEMMA`'s, and no static assertion stands at its position. `lemma_dbl_twice.c` is the must-verify control (a lemma written `CERASTES_LEMMA(...)`). Builds natively (the macro is nothing there, its `;` an empty declaration; the program shape of `lemma_file_scope_ghost.c`)
// Pre-registered from record 0074 item 13 ("Superseded in session 5": the owner's answer to the handoff's question 1, 2026-12-15, option (a)) and the edg-backend's probe `build/m4.5f3/s5/edg-backend-report-2.md` (rule R10), before any run (the frozen build `frozen/a` does not exist yet): one rejection `cerastes-ghost` at the marked line, in both modes (the edg-backend's t2.c and t2.cpp: attribute origin in `CERASTES_GHOST`'s range, no static assertion at its position; the lemma is not called)
#include <cerastes.h>

CERASTES_GHOST(void lem(int n)  // <- here
    CERASTES_REQUIRES(0 <= n && n < 1000)
    CERASTES_ENSURES(n < 1001)
{
});

int keep(int x)
{
  return x;
}
