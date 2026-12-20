// expect: verified
// expect: native-ok
// mode: c23, c++20
// The fix of byte_range_rejected.c: both ranges are arrays of char.
// Derived from tests/vlibc/negative/string_reject_byte_range_int.c and tests/vlibc/string_memcpy_port.c.
// tag::source[]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void good_copy(void)
{
  char a[16];
  char b[16] = "hello";
  memcpy(a, b, sizeof a);
  CERASTES_CHECK(a[0] == 'h');
}
// end::source[]
