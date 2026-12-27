// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23
// c-only: a row whose bound a parameter's redeclaration gives is C's composite type: C++ makes it another function
// twin: tests/memory/own_text_structure_row_bound.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the header's parameter is `int (*p)[]` and this file's definition gives the row its bound
#include "../headers/own_text_structure_row_unsized.h"

void put(int (*p)[5], int n)  // <- here
{
  if (n > 0)
  {
    p[0][4] = 1;
  }
}
