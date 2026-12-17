// expect: rejected cerastes-byte_range @ L12
// twin: tests/vlibc/string_result_discarded.c
// Pins: 0075 item 12 (home M8; C++): the `void *` result converted to `bool`: `byte_range` at the call
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: the rejection at the call [the audit's probe c18: the result of "memset" (a `void *`) is used other than discarded or converted to a pointer to plain `char`]
#include <cstring>
#include <cerastes.h>
#include <cstddef>

void f()
{
  char a[4];
  bool b = std::memset(a, 0, 4);  // <- here
  (void)b;
}
