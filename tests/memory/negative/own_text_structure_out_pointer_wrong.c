// expect: error check @ L15
// mode: c23, c++20
// twin: tests/memory/own_text_structure_out_pointer.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the check of the pointer that this body has just written through `out` is inverted
#include <stddef.h>
#include "../headers/own_text_structure_out_pointer.h"

struct widget {
  int n;
};

int widget_open(struct widget **out)
{
  *out = NULL;
  CERASTES_CHECK(*out != NULL);  // <- here
  return 0;
}

int main(void)
{
  struct widget *p = NULL;
  [[maybe_unused]] int got = widget_open(&p);
  return 0;
}
