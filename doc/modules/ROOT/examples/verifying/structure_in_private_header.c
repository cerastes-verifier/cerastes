// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ refuses `cerastes_owns(*c)` while the structure is incomplete
// The way out: the structure is defined in a header, one that only this file includes.
// tag::source[]
#include "../../../../../tests/memory/headers/own_text_structure_private.h"
#include "../../../../../tests/memory/headers/own_text_structure_private_def.h"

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
