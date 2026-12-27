// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23
// c-only: C++ refuses `cerastes_owns(*c)` while the structure is incomplete
// A header's contract owns a structure that this file defines: another file could give it other members.
// tag::source[]
#include "../../../../../tests/memory/headers/own_text_structure_private.h"

struct widget {
  int n;
  int m;
};

void widget_set(struct widget *w, int k)
{
  w->n = k;
  w->m = k;
}

int main(void)
{
  struct widget v = {0, 0};
  widget_set(&v, 1);
  return 0;
}
// end::source[]
