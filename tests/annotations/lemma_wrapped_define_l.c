// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 13 rule R10 (positive identification, not "everything but"): a lemma written through the program's own macro `#define L(...) CERASTES_LEMMA(__VA_ARGS__)` is accepted: the ghost attribute's token still originates in the replacement text of the header's `CERASTES_LEMMA`, whose expansion puts the anchor right before it, so whatever stands before `L` binds to the static assertion in both readings. The caller `use` relies on the lemma's `ensures` (the `check` of `x < 1001`). Builds natively (the macro is nothing there, and so are the contract macros and the ghost call).
// Pre-registered from record 0074 item 13 ("Superseded in session 5": the owner's answer to the handoff's question 1, 2026-12-15, option (a)) and the edg-backend's probe `build/m4.5f3/s5/edg-backend-report-2.md` (rule R10), before any run (the frozen build `frozen/a` does not exist yet): verifies in both modes (the edg-backend's report 2, t5.c/t6.c/s4.c: the attribute's token originates in the header's `CERASTES_LEMMA` text and the anchor's static assertion stands at the same position, so the wrapper is accepted). 
#include <cerastes.h>

#define L(...) CERASTES_LEMMA(__VA_ARGS__)

L(void lem(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
    CERASTES_ENSURES(n < 1001)
{
})

int use(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x + 1)
{
  CERASTES_GHOST(lem(x));
  CERASTES_CHECK(x < 1001);
  return x + 1;
}
