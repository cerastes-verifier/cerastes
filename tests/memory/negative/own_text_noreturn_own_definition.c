// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23
// c-only: `_Noreturn` is C's keyword
// twin: tests/memory/own_text_noreturn_written.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): this file's own definition of a header's function says `_Noreturn` and the header does not: the other files read the header
#include "../headers/own_text_noreturn_own_definition.h"
#include <stdlib.h>

_Noreturn void widget_quit(int x)  // <- here
{
  (void)x;
  abort();
}
