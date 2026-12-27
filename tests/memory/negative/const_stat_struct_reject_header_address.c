// expect: rejected cerastes-unsupported_expression @ tests/memory/headers/const_stat_struct_header_address.h:L13
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_header.c
// Pins: a header's contract names the address of a member of a header's `static const` structure: refused as in any contract
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include "../headers/const_stat_struct_header_address.h"

int above(const int *p)
{
  (void)p;
  return 0;
}
