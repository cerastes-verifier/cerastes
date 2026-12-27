// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c++20
// twin: tests/memory/own_text_structure_owned_macro.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a class this file defines, owned as a block by the header's contract
#include "../headers/own_text_structure_class.h"

class widget {  // <- here
public:
  int n;
  int m;
};

void widget_set(widget *w)
{
  w->n = 1;
  w->m = 1;
}
