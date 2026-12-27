// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_own_contract.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's predicate whose body owns a structure of this file through a member of the header's structure
#include "../headers/own_text_structure_predicate_member.h"

struct widget {  // <- here
  int n;
  int m;
};

void wrap_set(struct wrap *w)
{
  CERASTES_UNFOLD(has_inner(w));
  struct widget *p = w->in;
  CERASTES_UNFOLD(has_widget(p));
  p->m = 1;
  CERASTES_FOLD(has_widget(p));
  CERASTES_FOLD(has_inner(w));
}
