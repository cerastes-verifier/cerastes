// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_private.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's predicate over a structure this file defines, in the header's contract
#include "../headers/own_text_structure_predicate.h"

struct widget {  // <- here
  int n;
  int m;
};

void widget_set(struct widget *w)
{
  CERASTES_UNFOLD(has_widget(w));
  w->n = 1;
  w->m = 1;
  CERASTES_FOLD(has_widget(w));
}
