// expect: rejected cerastes-ghost @ L13
// expect: rejected cerastes-ghost @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/seq_in_check.c
// Pins: 0074 items 13 (b) and 15 (a ghost assignment to a ghost local, after the local's declaration), refused by Part E (every spec-only entity and statement, none of them used or not: the sweep reports each one); lifted by Part G (ghost locals and ghost assignments)
// Pre-registered from record 0074 (Part E), before any run: one rejection with the tag `ghost` per spec-only thing, in the sweep's reading of the edg-backend's work in progress (src/backend/annotation_checks.cpp `refuse_ghost_code`: every spec-only variable and every marked expression statement is reported at its own position): the declaration (the first line marked) and the assignment (the second). The briefing's first reading was one refusal at the declaration only; the code reports both. The first run may correct the form of an expect line (tag spelling, a count) with the reason written here (question 160). native-ok: the macro is nothing to another compiler
#include <cerastes.h>
#include <stddef.h>

int keep(int x)
{
  CERASTES_GHOST(int g = x);  // <- here
  CERASTES_GHOST(g = g + 1);  // <- here2
  return x;
}
