// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23
// c-only: C++ has no compatible types: `take(enum e)` there is another function than `take(unsigned)`
// twin: tests/memory/own_text_redeclared_same.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the same header and this file's definition has the first declaration's type: it agrees with one declaration and not with every one (a pin: the empty body proves nothing wrong)
#include <stdlib.h>
#include "../headers/own_text_redeclared_two_declarations_first.h"

void mode_take(unsigned v)  // <- here
{
  (void)v;
}
