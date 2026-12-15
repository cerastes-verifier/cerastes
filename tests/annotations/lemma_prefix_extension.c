// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 13 rule R10: a prefix before a direct `CERASTES_LEMMA(...)` that EDG accepts and every compiler builds (`__extension__`) stays accepted: the prefix binds to the anchor's static assertion in both readings (`__extension__ static_assert(...);` is an extension marker on a declaration that declares nothing). No existing test showed a prefix before a lemma accepted (grep of tests/ for `__extension__`, `[[deprecated]]`, `extern "C"`, `alignas` before `CERASTES_LEMMA`: none; `lemma_reject_extern_c_block.cpp` is a lemma inside a block). `[[deprecated]] CERASTES_LEMMA(...)` is accepted by EDG too but does not build natively (every compiler refuses an attribute list before the static assertion), so it has no must-verify here (native-ok is required of a positive); `extern "C"` is the refusal of `lemma_reject_extern_c_block.cpp`. The caller `use` relies on the lemma's `ensures` (the `check` of `x < 1001`). Builds natively (the macro is nothing there, and so are the contract macros and the ghost call).
// Pre-registered from record 0074 item 13 ("Superseded in session 5": the owner's answer to the handoff's question 1, 2026-12-15, option (a)) and the edg-backend's probe `build/m4.5f3/s5/edg-backend-report-2.md` (rule R10), before any run (the frozen build `frozen/a` does not exist yet): verifies in both modes (the edg-backend's report 2, t5.c/t6.c/s4.c: the attribute's token originates in the header's `CERASTES_LEMMA` text and the anchor's static assertion stands at the same position, so the wrapper is accepted). 
#include <cerastes.h>


__extension__ CERASTES_LEMMA(void lem(int n)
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
