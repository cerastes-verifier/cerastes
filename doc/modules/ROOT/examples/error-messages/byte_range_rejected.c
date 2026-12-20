// expect: rejected cerastes-byte_range @ L14
// mode: c23, c++20
// memcpy's byte ranges are plain char: a pointer to int is refused.
// Derived from tests/vlibc/negative/string_reject_byte_range_int.c.
// tag::source[]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void bad_copy(void)
{
  int a[4];
  char b[16] = "hello";
  memcpy(a, b, sizeof a);
}
// end::source[]
