// expect: rejected cerastes-unsupported_annotation @ L11
// mode: c23
// c-only: C++ has no compatible types: `take(enum e)` there is another function than `take(unsigned)`
// twin: tests/memory/own_text_redeclared_same.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the same behind a pointer that the header's contract owns
#include <stdlib.h>
#include "../headers/own_text_redeclared_enumeration_pointer.h"

enum e { A = 0, B = 1 };

void mode_put(enum e *p)  // <- here
{
  int k = 0;
  switch (*p)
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
