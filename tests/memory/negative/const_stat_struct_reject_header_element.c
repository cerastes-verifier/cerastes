// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/const_stat_struct_header_element.h:L13
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_header.c
// Pins: question 841: an element of an array member of a header's `static const` structure in a header's contract is refused
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include "../headers/const_stat_struct_header_element.h"

int measure(void)
{
  return 1;
}

int main(void)
{
  int r = measure();
  return r - r;
}
