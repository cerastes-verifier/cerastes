// expect: rejected cerastes-unsupported_annotation @ L8
// mode: c23
// c-only: a row whose bound a parameter's redeclaration gives is C's composite type: C++ makes it another function
// twin: tests/memory/own_text_structure_row_bound.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the header's parameter is `int (*p)[][3]`: the bound that this file gives is the outer row's
#include "../headers/own_text_structure_row_nested.h"

void put(int (*p)[4][3], int n)  // <- here
{
  if (n > 0)
  {
    p[0][3][2] = 1;
  }
}
