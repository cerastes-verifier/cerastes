// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23
// c-only: C++ refuses `cerastes_owns(*w)` while the structure is incomplete (question 1019)
// twin: tests/memory/own_text_structure_opaque.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's `cerastes_reads` over a structure this file defines: the body reads a member the caller's structure lacks
#include "../headers/own_text_structure_reads.h"

struct widget {  // <- here
  int n;
  int m;
};

void widget_look(struct widget *w)
{
  [[maybe_unused]] int got = w->m;
  CERASTES_CHECK(got == w->m);
}
