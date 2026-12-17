// expect: rejected cerastes-unsupported_type @ L14
// expect: rejected cerastes-byte_range @ L15
// mode: c23, c++20
// twin: tests/vlibc/string_memset_sites.c
// Pins: 0075 item 12 (home M8): a `void *` variable for a byte range has no known pointee: `byte_range` at the call (beside the front end's `unsupported_type` at the variable, which is its own refusal, so both are expected)
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: the rejection at the call [the audit's probe b11: ]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void f(void)
{
  char a[4];
  void *v = a;
  memset(v, 0, 4);  // <- here
}
