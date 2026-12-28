// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c++20
// twin: tests/memory/own_text_structure_opaque.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): C++: a header's signature passes by value a class that this file defines
#include "../headers/own_text_structure_by_value_class.h"

struct widget {  // <- here
  int a;
};

int widget_take(widget v, int k)
{
  return k;
}
