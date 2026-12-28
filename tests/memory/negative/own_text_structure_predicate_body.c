// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_own_contract.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the body of a header's predicate owns a structure this file defines, reached by this file's own contract
#include "../headers/own_text_structure_predicate_body.h"

struct widget {  // <- here
  int n;
  int m;
};

void widget_set(struct widget *w)
    CERASTES_REQUIRES(has_widget(w))
    CERASTES_ENSURES(has_widget(w))
{
  CERASTES_UNFOLD(has_widget(w));
  w->m = 1;
  CERASTES_FOLD(has_widget(w));
}
