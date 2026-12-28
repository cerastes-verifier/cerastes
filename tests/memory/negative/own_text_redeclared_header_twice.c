// expect: rejected cerastes-unsupported_annotation @ L6
// mode: c23
// c-only: C++ has no compatible types: the second declaration is its front end's error
// twin: tests/memory/own_text_redeclared_two_headers.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): one header declares a function twice with different, compatible types and this file declares nothing of it (a pin: every file reads the same header)
#include "../headers/own_text_redeclared_header_twice.h"  // <- here

int main(void)
{
  return 0;
}
