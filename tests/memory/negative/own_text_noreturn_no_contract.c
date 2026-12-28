// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23
// c-only: `_Noreturn` is C's keyword
// twin: tests/memory/own_text_noreturn_written.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): this file declares a header's function that has no contract again with `_Noreturn`: its calls would take it never to return, while the file that defines it returns
#include "../headers/own_text_noreturn_no_contract.h"

_Noreturn void widget_halt(int x);  // <- here

int main(void)
{
  widget_halt(1);
  CERASTES_CHECK(1 == 0);
  return 0;
}
