// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23, c++20
// twin: tests/memory/own_text_structure_uncovered_member.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's `CERASTES_OWNING_N` parameter over a structure this file defines
#include <stddef.h>
#include "../headers/own_text_structure_owning_count_param.h"

struct widget {  // <- here
  int n;
  int m;
};

void widget_drop_all(int n, struct widget *v CERASTES_OWNING_N(n))
{
  if (v == NULL)
  {
    return;
  }
  v[1].m = 0;
}
