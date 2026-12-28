// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/own_text_structure_extern_scalar.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): `own_text_counter < 10` held before the increment, not after it
#include "../headers/own_text_structure_extern_scalar.h"

int own_text_counter;

void counter_bump(void)
{
  own_text_counter = own_text_counter + 1;
  CERASTES_CHECK(own_text_counter < 10);  // <- here
}

int main(void)
{
  return 0;
}
