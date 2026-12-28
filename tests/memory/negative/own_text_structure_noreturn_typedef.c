// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23, c++20
// twin: tests/memory/own_text_structure_by_value_header.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the same with the GNU attribute, the structure behind a header's typedef
#include "../headers/own_text_structure_noreturn_typedef.h"
#include <stdlib.h>

struct widget {  // <- here
  long a;
  long b;
  bool c;
};

void widget_die(struct widget v)
{
  long x = v.c;
  CERASTES_CHECK(x == 0 || x == 1);
  exit(x == 0 || x == 1 ? 0 : 1);
}
