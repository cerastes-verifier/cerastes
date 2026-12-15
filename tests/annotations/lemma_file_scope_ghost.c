// expect: rejected cerastes-ghost @ L9
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 13 (Audit L2 should-fix 1, now rule R10): `CERASTES_GHOST(G);` at file scope, with its own `;`, is no longer a lemma spelling: it has no anchor (for cerastes the attribute-declaration `[[cerastes::ghost(G)]];`, for another compiler an empty declaration), so a prefix before it binds to the attribute-declaration for cerastes and to an empty declaration natively; it is refused, `ghost`, at its line. The file still builds natively (the macro is nothing there: native-ok kept)
// Pre-registered from Audit L2 (auditor-report-3.md finding 1: the raw `[[cerastes::ghost(G)]];` and a file-scope `CERASTES_GHOST(G);` are lemma spellings whose `;` stays in both readings; record 0074 item 13) and the orchestrator's round 3, before any run: verifies in both modes; native-ok in both (an empty declaration is valid C++11 and accepted by `-Wall -Wextra` in C23)
// Re-expected by the owner's answer to the handoff's question 1 (2026-12-15, option (a); record 0074 item 13, "Superseded in session 5"; pre-approved by it, precedent pp_char_sep_harmless.c's Q-s4-1): a lemma is written `CERASTES_LEMMA(...)` and in no other spelling, because only that macro puts the anchor (a file-scope static assertion) before the ghost attribute, so tokens written before it bind to the same thing for every compiler. Rule R10 refuses `CERASTES_GHOST(G);` at file scope with tag `ghost` at the lemma's line (the `at` of rules R1 to R9, the line of the spelling's first token), once; the call in `use` is not reported (a refused lemma is never read). Verdict changed from `verified`. The body is unchanged; the program with the lemma written through the macro is the must-verify `lemma_wrapped_define_w.c` (a lemma through `#define W CERASTES_LEMMA`)
#include <cerastes.h>

CERASTES_GHOST(void lem(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
    CERASTES_ENSURES(n < 1001)
{
});

int use(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x + 1)
{
  CERASTES_GHOST(lem(x));
  CERASTES_CHECK(x < 1001);
  return x + 1;
}
