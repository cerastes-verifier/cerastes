// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23
// c-only: `_Noreturn` is C's keyword
// twin: tests/memory/own_text_noreturn_written.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): this file declares a header's function again with `_Noreturn`: its calls would take it never to return, while the file that defines it proves a function that does
#include "../headers/own_text_noreturn_added.h"

_Noreturn void widget_stop(int x);  // <- here

int main(void)
{
  widget_stop(1);
  CERASTES_CHECK(1 == 0);
  return 0;
}
