// expect: error check @ L15
// mode: c23, c++20
// twin: tests/memory/own_text_structure_owned_macro.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the check of the member that this body has just written is off by one
#include "../headers/own_text_structure_owned.h"

struct widget {
  int n;
};

void widget_set(struct widget *w)
    OWN_TEXT_OWNED(w)
{
  w->n = 1;
  CERASTES_CHECK(w->n == 2);  // <- here
}

int main(void)
{
  return 0;
}
