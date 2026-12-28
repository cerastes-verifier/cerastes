// expect: rejected cerastes-verifier_header_name @ L8
// expect: rejected cerastes-verifier_header_name @ L15
// mode: c++20
// Pins: record 0083 item 10: a program's own `vlibc_abs` of another type behind a bare `<stdlib.h>`: cerastes would call vlibc's `vlibc_abs(int)`, the build calls the program's `vlibc_abs(long)` (question 2145). Both the declaration and the call read the name. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_included_after_shim.c
#include <stdlib.h>

int vlibc_abs(long x)  // <- here
{
  return x == 0 ? 0 : 7;
}

int arm(void)
{
  return vlibc_abs(1);  // <- here
}
