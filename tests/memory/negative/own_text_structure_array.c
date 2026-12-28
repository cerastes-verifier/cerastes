// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23, c++20
// twin: tests/memory/own_text_structure_extern_scalar.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): `extern int table[];` owned by the header's contract, the bound given by this file's definition
#include "../headers/own_text_structure_array.h"

int own_text_table[2];  // <- here

void table_fill(void)
{
  own_text_table[1] = 1;
}
