// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23
// c-only: C++ has no compatible types: `take(enum e)` there is another function than `take(unsigned)`
// twin: tests/memory/own_text_redeclared_same.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the header declares the function twice, `unsigned` with the contract and then the compatible enumeration, and this file defines it with the second: it agrees with one declaration and not with every one
#include <stdlib.h>
#include "../headers/own_text_redeclared_two_declarations.h"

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
