// expect: rejected cerastes-byte_range @ L13
// mode: c23, c++20
// twin: tests/vlibc/string_result_discarded.c
// Pins: 0075 item 12 (home M8): the `void *` result as the left operand of a comma: `byte_range` at the call
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: the rejection at the call [the audit's probe b18: the result of "memset" (a `void *`) is used other than discarded or converted to a pointer to plain `char`]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void f(void)
{
  char a[4];
  char c = (memset(a, 0, 4), a[0]);  // <- here
  (void)c;
}
