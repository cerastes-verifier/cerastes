// expect: rejected cerastes-ghost @ L8
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 13 (Audit L2 should-fix 1, now rule R10): a lemma written with the raw attribute spelling, `[[cerastes::ghost(G)]];` at file scope with the contract written as raw attributes too (no `<cerastes.h>`), has no anchor before the attribute, so a prefix written before it would bind to the attribute-declaration for cerastes and to the next real declaration natively: it is refused, `ghost`, at its line (tokens before the attribute, none here, do not matter: positive identification refuses the spelling). The raw attributes stand inside `#ifdef __CERASTES__` (another compiler does not know them: the `#else` is the same program without them), so the file still builds natively (native-ok kept). The twin `negative/lemma_raw_spelling_wrong_ensures.c` is refused the same way
// Pre-registered from Audit L2 (auditor-report-3.md finding 1: the raw `[[cerastes::ghost(G)]];` and a file-scope `CERASTES_GHOST(G);` are lemma spellings whose `;` stays in both readings; record 0074 item 13) and the orchestrator's round 3, before any run: verifies in both modes (Audit L2's probes a/a13.c, a13x.cpp verified; the file with the `#ifdef` verified on build/cerastes: 2 functions, the lemma counted)
// Re-expected by the owner's answer to the handoff's question 1 (2026-12-15, option (a); record 0074 item 13, "Superseded in session 5"; pre-approved by it, precedent pp_char_sep_harmless.c's Q-s4-1): a lemma is written `CERASTES_LEMMA(...)` and in no other spelling, because only that macro puts the anchor (a file-scope static assertion) before the ghost attribute, so tokens written before it bind to the same thing for every compiler. Rule R10 refuses the raw `[[cerastes::ghost(G)]];` lemma at file scope with tag `ghost` at the lemma's line (the `at` of rules R1 to R9, the line of the spelling's first token), once; the call in `use` is not reported (a refused lemma is never read). Verdict changed from `verified`. The body is unchanged; the program with the lemma written through the macro is the must-verify `lemma_wrapped_define_l.c` (a lemma through `#define L(...) CERASTES_LEMMA(__VA_ARGS__)`)
#ifdef __CERASTES__
[[cerastes::ghost(void lem(int n)
    [[cerastes::requires(0 <= n && n < 1000)]]
    [[cerastes::ensures(n < 1001)]]
{
})]];

int use(int x)
    [[cerastes::requires(0 <= x && x < 1000)]]
    [[cerastes::ensures(r, r == x + 1)]]
{
  [[cerastes::ghost(lem(x))]];
  [[cerastes::check(x < 1001)]];
  return x + 1;
}
#else
int use(int x)
{
  return x + 1;
}
#endif
