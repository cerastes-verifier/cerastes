// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_callback_header.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's contract type owns a structure this file defines
#include "../headers/own_text_structure_contract_type.h"

struct widget {  // <- here
  int n;
  int m;
};

static void set_both(struct widget *w)
    CERASTES_REQUIRES(cerastes_owns_block(w))
    CERASTES_ENSURES(cerastes_owns_block(w))
{
  w->n = 1;
  w->m = 1;
}

widget_fn *widget_setter(void)
{
  return set_both;
}
