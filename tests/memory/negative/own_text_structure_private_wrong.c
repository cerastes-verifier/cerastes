// expect: error precondition @ L18
// mode: c23
// c-only: C++ refuses `cerastes_owns(*w)` while the structure is incomplete (question 1019)
// twin: tests/memory/own_text_structure_private.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the header's precondition `0 <= k` is violated by one
#include "../headers/own_text_structure_private.h"
#include "../headers/own_text_structure_private_def.h"

void widget_set(struct widget *w, int k)
{
  w->n = k;
  w->m = k;
}

int main(void)
{
  struct widget v = {0, 0};
  widget_set(&v, -1);  // <- here
  return 0;
}
