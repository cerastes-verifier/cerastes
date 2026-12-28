// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23
// c-only: `_Noreturn` is C's keyword
// twin: tests/memory/own_text_noreturn_written.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): one declaration gives `_Noreturn` to a function of this file and, in its second declarator, to a header's function: its calls would take it never to return (before the EDG pin with fork 0037 this ended in exit 3)
#include "../headers/own_text_noreturn_added_declarators.h"

_Noreturn void widget_abort(void), widget_drain(void);  // <- here

int main(void)
{
  widget_drain();
  CERASTES_CHECK(1 == 0);
  return 0;
}
