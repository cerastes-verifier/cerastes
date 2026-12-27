// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23
// c-only: C++ refuses `cerastes_owns(*w)` while the structure is incomplete (question 1019)
// twin: tests/memory/own_text_structure_private.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a structure behind the header's `typedef struct widget widget_t;`
#include "../headers/own_text_structure_typedef.h"

struct widget {  // <- here
  int n;
  int m;
};

void widget_set(widget_t *w, int k)
{
  w->n = k;
  w->m = k;
}
