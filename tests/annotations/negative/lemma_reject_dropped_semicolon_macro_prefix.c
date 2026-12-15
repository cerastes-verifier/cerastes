// expect: frontend-error wrong_entity_for_attribute @ L8
// mode: c23, c++20
// twin: tests/annotations/lemma_wrapped_define_w.c
// Pins: 0074 item 13 (Audit L2 should-fix 1): `CERASTES_GHOST(G)` after `__attribute__((constructor))`, no `;` (a04.c): the `;` the attribute-declaration needs is missing, so the front end refuses the attribute (#1835 `wrong_entity_for_attribute`, `attribute "cerastes::ghost" does not apply here`) and no lemma is read; with the `;` the spelling is still refused, `ghost`, since the owner's answer of 2026-12-15 (record 0074 item 13: a lemma is written `CERASTES_LEMMA(...)` and in no other spelling; the raw attribute and `CERASTES_GHOST(G);` at file scope are refused: `lemma_raw_spelling.c`, `lemma_file_scope_ghost.c`); the must-verify control is `lemma_wrapped_define_w.c`. The prefix binds to the next declaration for another compiler, which is why the `;` is not optional
// Pre-registered from Audit L2 (auditor-report-3.md finding 1: the raw `[[cerastes::ghost(G)]];` and a file-scope `CERASTES_GHOST(G);` are lemma spellings whose `;` stays in both readings; record 0074 item 13) and the orchestrator's round 3, before any run: one front-end error `wrong_entity_for_attribute` (#1835) at the marked line (Audit L2's probes a/a02.c, a04.c, a05.c, a14.c and their C++ twins printed it at that line; there the lemma was also called, here it is not, so no second diagnostic)
#include <cerastes.h>

__attribute__((constructor)) CERASTES_GHOST(void lem(int n) CERASTES_REQUIRES(0 <= n && n < 1000) { })  // <- here

int keep(int x)
{
  return x;
}
