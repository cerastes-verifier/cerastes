// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23, c++20
// twin: tests/memory/own_text_structure_uncovered_member.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's bare `CERASTES_OWNING` parameter over a structure this file defines
#include <stddef.h>
#include "../headers/own_text_structure_owning_param.h"

struct widget {  // <- here
  int n;
  int m;
};

void widget_drop(struct widget *w CERASTES_OWNING)
{
  if (w == NULL)
  {
    return;
  }
  w->m = 0;
}
