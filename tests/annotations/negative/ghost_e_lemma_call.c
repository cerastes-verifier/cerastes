// expect: rejected cerastes-ghost @ L11
// expect: rejected cerastes-ghost @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/seq_in_function_contract.c
// Pins: 0074 items 13 (b) and 16 (a lemma call statement), refused by Part E (every spec-only entity and statement); lifted by Part L (lemmas): the lemma's definition (the first line marked) and the call statement (the second) are each reported, as the sweep reports every spec-only routine and every marked expression statement
// Pre-registered from record 0074 (Part E), before any run: one rejection with the tag `ghost` per spec-only thing (the message of the first names Part L, of the call Part G: the sweep's `local` text for a ghost statement in a body); the briefing's first reading was the lemma's line only; the edg-backend's code (src/backend/annotation_checks.cpp `refuse_ghost_code`) reports both. The first run may correct the form of an expect line (a count, tag spelling) with the reason written here (question 160). native-ok: both macros are nothing to another compiler
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x) CERASTES_REQUIRES(x >= 0) { })  // <- here

int keep(int x)
{
  CERASTES_GHOST(lem(1));  // <- here2
  return x;
}
