// expect: error check @ L16
// mode: c23, c++20
// twin: tests/memory/own_text_structure_by_value_header.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the callee has its own copy of the structure: the check of the caller's member is off by one
#include "../headers/own_text_structure_by_value_header.h"

int widget_get(struct widget v)
{
  return v.n;
}

int main(void)
{
  struct widget v = {3};
  [[maybe_unused]] int got = widget_get(v);
  CERASTES_CHECK(v.n == 4);  // <- here
  return 0;
}
