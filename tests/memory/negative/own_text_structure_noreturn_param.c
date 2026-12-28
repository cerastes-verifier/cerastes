// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23
// c-only: `_Noreturn` is C's keyword
// twin: tests/memory/own_text_structure_by_value_header.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's `_Noreturn` function, without an annotation, takes by value a structure that this file defines
#include "../headers/own_text_structure_noreturn_param.h"
#include <stdlib.h>

struct widget {  // <- here
  long a;
  long b;
  bool c;
};

_Noreturn void widget_die(struct widget v)
{
  long x = v.c;
  CERASTES_CHECK(x == 0 || x == 1);
  exit(x == 0 || x == 1 ? 0 : 1);
}
