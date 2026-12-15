// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_wrapped_define_w.c
// Pins: 0074 item 13 (rule R10; was the twin of `lemma_file_scope_ghost.c`, a wrong `ensures` failing at the lemma's closing line): the file-scope `CERASTES_GHOST(G);` lemma with ensures `n < 999` under `requires n < 1000` is now refused as a spelling, `ghost`, at the lemma's line, before its postcondition is looked at. The must-fail twin of the must-verify `lemma_wrapped_define_w.c`, whose twin `negative/lemma_wrapped_define_w_wrong_ensures.c` carries the wrong `ensures` check
// Pre-registered from Audit L2 (auditor-report-3.md finding 1: the raw `[[cerastes::ghost(G)]];` and a file-scope `CERASTES_GHOST(G);` are lemma spellings whose `;` stays in both readings; record 0074 item 13) and the orchestrator's round 3, before any run: one error `postcondition` at the marked line (the closing `});` line)
// Re-expected by the owner's answer to the handoff's question 1 (2026-12-15, option (a); record 0074 item 13, "Superseded in session 5"; pre-approved by it, precedent pp_char_sep_harmless.c's Q-s4-1): a lemma is written `CERASTES_LEMMA(...)` and in no other spelling, because only that macro puts the anchor (a file-scope static assertion) before the ghost attribute, so tokens written before it bind to the same thing for every compiler. Rule R10 refuses `CERASTES_GHOST(G);` at file scope with tag `ghost` at the lemma's line (the `at` of rules R1 to R9, the line of the spelling's first token), once; the call in `use` is not reported (a refused lemma is never read). Verdict changed from `error postcondition @ L13`. The body is unchanged; the program with the lemma written through the macro is the must-verify `lemma_wrapped_define_w.c`
#include <cerastes.h>

CERASTES_GHOST(void lem(int n)  // <- here
    CERASTES_REQUIRES(0 <= n && n < 1000)
    CERASTES_ENSURES(n < 999)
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
