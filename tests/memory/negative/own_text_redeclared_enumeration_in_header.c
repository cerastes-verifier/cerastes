// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23
// c-only: C++ has no compatible types: `take(enum e)` there is another function than `take(unsigned)`
// twin: tests/memory/own_text_enumeration_in_header.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the same with the enumeration in the header, so that no file completes anything
#include <stdlib.h>
#include "../headers/own_text_redeclared_enumeration_in_header.h"

void mode_take(enum e v)  // <- here
{
  int k = 0;
  switch (v)
  {
    case A:
      k = 1;
      break;
    case B:
      k = 2;
      break;
  }
  CERASTES_CHECK(k != 0);
  if (k == 0)
  {
    exit(3);
  }
}
