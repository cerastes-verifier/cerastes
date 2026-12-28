// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_owned_macro.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's `cerastes_owns_block` over a structure this file defines: its members are what the block is
#include "../headers/own_text_structure_block.h"

struct widget {  // <- here
  int n;
  int m;
};

void widget_set(struct widget *w, int k)
{
  w->n = k;
  w->m = k;
}
