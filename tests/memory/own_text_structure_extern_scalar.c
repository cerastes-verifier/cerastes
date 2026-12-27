// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): `extern int counter;` in the header, defined in this file, named by the header's contract
#include "headers/own_text_structure_extern_scalar.h"

int own_text_counter;

void counter_bump(void)
{
  own_text_counter = own_text_counter + 1;
}

int main(void)
{
  return 0;
}
