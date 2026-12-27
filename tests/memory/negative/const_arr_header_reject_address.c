// expect: rejected cerastes-unsupported_expression @ tests/memory/headers/const_arr_header_address.h:L12
// mode: c23, c++20
// twin: tests/memory/const_arr_header.c
// Pins: a header's contract names the address of an element of its `static const` array of structures: refused as in any contract
// Pre-registered from record 0078 item 7 (Part A), before any run
#include "../headers/const_arr_header_address.h"

int above(const int *p)
{
  (void)p;
  return 0;
}
