// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ refuses `cerastes_owns(*w)` while the structure is incomplete (question 1019)
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the structure is completed in a private header that only this file includes: the way out
#include "headers/own_text_structure_private.h"
#include "headers/own_text_structure_private_def.h"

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
