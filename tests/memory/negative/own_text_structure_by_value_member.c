// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_plain_member.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a function pointer member of a header's structure returns by value a structure that this file defines
#include "../headers/own_text_structure_by_value_member.h"

struct widget {  // <- here
  long a, b, c, d, e;
};

static struct widget make_five(int k)
{
  struct widget v = {k, k, k, k, k};
  return v;
}

void ops_fill(struct widget_ops *o)
{
  o->make = make_five;
}
