// expect: rejected cerastes-verifier_header_name @ L9
// mode: c23, c++20
// Pins: record 0083 item 10: where the program defined a vlibc header's guard itself, the header's body is skipped in the build and the `<vlibc/...>` line brings no `<cerastes.h>` (the advisor's B3). Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_vlibc_string_brings_cerastes.c
#define VLIBC_STDLIB_H
#include <string.h>
#include <vlibc/stdlib.h>

#ifdef CERASTES_H  // <- here
#define ARM 1
#else
#define ARM 2
#endif

int arm(void)
{
  return ARM;
}
