// expect: error check @ L13
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lit_macro_init_program_header.c
// Pins: the second array of the line is claimed to start with 'g': both hold "hdr"
// Pre-registered from record 0075 item 2 and question 637 (Part A's array initializers share the written-literal predicate; edg-backend-c2's probe pa/m6.c (with m6.h)) (Part C1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
#include "../headers/lit_macro_init_hdr.h"
static char a[] = HDR, b[] = HDR;
int main(void)
{
  CERASTES_CHECK(b[0] == 'g');  // <- here
  return a[0] + b[0];
}
