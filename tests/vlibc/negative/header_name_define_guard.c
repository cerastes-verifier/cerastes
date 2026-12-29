// expect: rejected cerastes-verifier_header_name @ L6
// mode: c23, c++20
// Pins: record 0083 item 10: a write is a read: `#define VLIBC_STDLIB_H` before `#include <vlibc/stdlib.h>` skips the header's body in the build (the advisor's B2). Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_vlibc_string_brings_cerastes.c
#include <stdlib.h>
#define VLIBC_STDLIB_H  // <- here
#include <vlibc/stdlib.h>

int arm(void)
{
  return 1;
}
