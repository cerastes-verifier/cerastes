// expect: rejected cerastes-unsupported_expression @ tests/memory/headers/const_stat_scalar_header_address.h:L7
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_header.c
// Pins: a contract of a header names the address of a header's `static const`: refused as `&K` in any contract is, before question 841's scan (record 0076 item 8) is reached
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include "../headers/const_stat_scalar_header_address.h"

int above(const int *p)
{
  (void)p;
  return 0;
}
