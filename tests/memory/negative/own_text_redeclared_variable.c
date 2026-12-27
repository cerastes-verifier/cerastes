// expect: rejected cerastes-unsupported_annotation @ L11
// mode: c23
// c-only: C++ has no compatible types: `take(enum e)` there is another function than `take(unsigned)`
// twin: tests/memory/own_text_redeclared_same.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): this file defines a header's `unsigned` variable as a compatible enumeration, which the header's contract owns; C's two definitions link only with -fcommon, so this is a pin of the rule's clause for variables
#include <stdlib.h>
#include "../headers/own_text_redeclared_variable.h"

enum e { A = 0, B = 1 };

enum e own_text_mode = A;  // <- here

void mode_check(void)
{
  int k = 0;
  switch (own_text_mode)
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
