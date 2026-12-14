// expect: error postcondition @ L13
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_file_scope_ghost.c
// Pins: 0074 item 13 (the twin of `lemma_file_scope_ghost.c`): the lemma ensures `n < 999` under `requires n < 1000`: one error, `postcondition`, at the lemma's closing line
// Pre-registered from Audit L2 (auditor-report-3.md finding 1: the raw `[[cerastes::ghost(G)]];` and a file-scope `CERASTES_GHOST(G);` are lemma spellings whose `;` stays in both readings; record 0074 item 13) and the orchestrator's round 3, before any run: one error `postcondition` at the marked line (the closing `});` line)
#include <cerastes.h>

CERASTES_GHOST(void lem(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
    CERASTES_ENSURES(n < 999)
{
});  // <- here

int use(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x + 1)
{
  CERASTES_GHOST(lem(x));
  CERASTES_CHECK(x < 1001);
  return x + 1;
}
