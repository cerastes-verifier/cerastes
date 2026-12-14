// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 13 (Audit L2 should-fix 1): `CERASTES_GHOST(G);` at file scope, with its own `;`, is a lemma spelling: for cerastes the attribute-declaration `[[cerastes::ghost(G)]];`, for another compiler an empty declaration (`;`), so the `;` is in both readings and nothing written before it can reach the next declaration (Audit L2's a/a12.c, a12x.cpp verified; the prefixed forms are the pins `lemma_reject_dropped_semicolon_*`)
// Pre-registered from Audit L2 (auditor-report-3.md finding 1: the raw `[[cerastes::ghost(G)]];` and a file-scope `CERASTES_GHOST(G);` are lemma spellings whose `;` stays in both readings; record 0074 item 13) and the orchestrator's round 3, before any run: verifies in both modes; native-ok in both (an empty declaration is valid C++11 and accepted by `-Wall -Wextra` in C23)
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
