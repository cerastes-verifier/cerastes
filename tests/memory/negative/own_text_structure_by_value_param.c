// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_opaque.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's signature passes by value a structure that this file defines: the two files pass it in different ways
#include "../headers/own_text_structure_by_value_param.h"

struct widget {  // <- here
  int a;
};

int widget_take(struct widget v, int k)
{
  return k;
}
