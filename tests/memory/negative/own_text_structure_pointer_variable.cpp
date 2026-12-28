// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c++20
// twin: tests/memory/own_text_structure_function_types.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's variable holds a function type that passes by value a structure this file defines
#include "../headers/own_text_structure_pointer_variable.h"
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

void hook_set(void)
    CERASTES_REQUIRES(cerastes_owns(own_text_widget_hook))
    CERASTES_ENSURES(cerastes_owns(own_text_widget_hook) && own_text_widget_hook != nullptr)
{
  own_text_widget_hook = mine;
}
