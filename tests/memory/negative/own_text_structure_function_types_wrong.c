// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/own_text_structure_function_types.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): each callee has its own copy of the structure: the check of the caller's member is off by one
#include "../headers/own_text_structure_function_types.h"

int (*own_text_widget_hook)(struct widget v);

static int widget_n(struct widget v)
{
  return v.n;
}

int main(void)
{
  struct widget v = {3};
  widget_fn *f = widget_n;
  struct widget_ops o = {widget_n};
  own_text_widget_hook = widget_n;
  [[maybe_unused]] int by_type = f(v);
  [[maybe_unused]] int by_member = o.get(v);
  [[maybe_unused]] int by_variable = own_text_widget_hook(v);
  CERASTES_CHECK(v.n == 4);  // <- here
  return 0;
}
