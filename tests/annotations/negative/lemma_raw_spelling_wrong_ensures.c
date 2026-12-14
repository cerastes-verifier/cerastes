// expect: error postcondition @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_raw_spelling.c
// Pins: 0074 item 13 (the twin of `lemma_raw_spelling.c`): the raw lemma ensures `n < 999` under `requires n < 1000`, which does not follow: one error, `postcondition`, at the lemma's closing line
// Pre-registered from Audit L2 (auditor-report-3.md finding 1: the raw `[[cerastes::ghost(G)]];` and a file-scope `CERASTES_GHOST(G);` are lemma spellings whose `;` stays in both readings; record 0074 item 13) and the orchestrator's round 3, before any run: one error `postcondition` at the marked line (a lemma's postcondition row is at its closing brace, Audit L's attack list). UNSURE: the line of the marker (the closing `})]];` line)
#ifdef __CERASTES__
[[cerastes::ghost(void lem(int n)
    [[cerastes::requires(0 <= n && n < 1000)]]
    [[cerastes::ensures(n < 999)]]
{
})]];  // <- here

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
