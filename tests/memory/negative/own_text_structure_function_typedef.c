// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23, c++20
// twin: tests/memory/own_text_structure_function_types.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's typedef of a function type that passes by value a structure this file defines
#include "../headers/own_text_structure_function_typedef.h"
#include <stdlib.h>

struct widget {  // <- here
  long a;
  long b;
  bool c;
};

static void mine(struct widget v)
{
  long x = v.c;
  CERASTES_CHECK(x == 0 || x == 1);
  if (x != 0 && x != 1)
  {
    exit(3);
  }
}

widget_fn *widget_pick(void)
    CERASTES_ENSURES(r, r != nullptr)
{
  return mine;
}
