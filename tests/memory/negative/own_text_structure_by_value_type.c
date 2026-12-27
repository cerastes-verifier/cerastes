// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_callback_header.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's contract type passes by value a structure that this file defines
#include "../headers/own_text_structure_by_value_type.h"

struct widget {  // <- here
  int a;
};

static int take(struct widget v, int k)
    CERASTES_REQUIRES(0 <= k)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}

widget_take_fn *widget_taker(void)
{
  return take;
}
