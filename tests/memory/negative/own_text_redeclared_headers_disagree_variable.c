// expect: rejected cerastes-unsupported_annotation @ L7
// mode: c23
// c-only: C++ has no compatible types: the second declaration is its front end's error
// twin: tests/memory/own_text_redeclared_two_headers.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): two headers of one unit declare a variable with different, compatible types; this file defines it with the second header's type (a pin: nothing uses the variable)
#include "../headers/own_text_redeclared_headers_disagree_variable_enum.h"
#include "../headers/own_text_redeclared_headers_disagree_variable_unsigned.h"  // <- here

unsigned own_text_level;

int main(void)
{
  return 0;
}
