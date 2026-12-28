// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_private.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's range atom over a structure this file defines: the element's size is this file's
#include "../headers/own_text_structure_range.h"

struct widget {  // <- here
  int n;
  int m;
};

void widget_clear(struct widget *v, int n)
{
  v[1].n = 0;
}
