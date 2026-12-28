// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23
// c-only: `enum e;` without a fixed base is C's extension: C++ has no such declaration
// twin: tests/memory/own_text_enumeration_fixed_base.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a function pointer member of a header's structure takes by value an enumeration that this file completes
#include <stdlib.h>
#include "../headers/own_text_enumeration_member.h"

enum e { A = 0, B = 1 };  // <- here

static void mine(enum e v)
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

void ops_set(struct ops *o)
{
  o->f = mine;
}
