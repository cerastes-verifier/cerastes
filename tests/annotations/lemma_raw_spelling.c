// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 13 (Audit L2 should-fix 1): a lemma written with the raw attribute spelling, `[[cerastes::ghost(G)]];` at file scope with the contract written as raw attributes too (no `<cerastes.h>`), is the same lemma as `CERASTES_LEMMA(G)` for cerastes: read, verified and called, the caller relying on its postcondition (`x < 1001`). The raw attributes stand inside `#ifdef __CERASTES__` (another compiler does not know them: the `#else` is the same program without them), so the test builds natively; the twin `negative/lemma_raw_spelling_wrong_ensures.c` fails only if the `__CERASTES__` branch is the one read
// Pre-registered from Audit L2 (auditor-report-3.md finding 1: the raw `[[cerastes::ghost(G)]];` and a file-scope `CERASTES_GHOST(G);` are lemma spellings whose `;` stays in both readings; record 0074 item 13) and the orchestrator's round 3, before any run: verifies in both modes (Audit L2's probes a/a13.c, a13x.cpp verified; the file with the `#ifdef` verified on build/cerastes: 2 functions, the lemma counted)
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
