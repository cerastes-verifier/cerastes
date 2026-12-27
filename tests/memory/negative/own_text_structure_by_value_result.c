// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_private.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's signature returns by value a structure that this file defines: its size says where the result is written
#include "../headers/own_text_structure_by_value_result.h"

struct widget {  // <- here
  long a, b, c, d, e;
};

struct widget widget_make(int k)
{
  struct widget v = {k, k, k, k, k};
  return v;
}
