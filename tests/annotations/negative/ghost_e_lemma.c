// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/seq_in_function_contract.c
// Pins: 0074 items 13 (a) and 16 (a lemma at file scope), refused by Part E (every spec-only entity and statement); lifted by Part L (lemmas), which re-expects this test and ghost_e_lemma_call.c
// Pre-registered from record 0074 (Part E), before any run and before the edg-backend reported the refusal: one rejection with the tag `ghost` (the message names Part L) at the lemma's line; the first run may correct the form of the expect line (tag spelling), never its line or the verdict, with the reason written here (question 160). native-ok: `CERASTES_LEMMA` is nothing to another compiler
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x) CERASTES_REQUIRES(x >= 0) { })  // <- here

int keep(int x)
{
  return x;
}
