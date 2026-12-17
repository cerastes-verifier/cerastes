// expect: rejected cerastes-byte_range @ L12
// twin: tests/vlibc/string_result_discarded.c
// Pins: 0075 item 12 (home M8; C++): `reinterpret_cast<unsigned char *>` of the `void *` result: `byte_range` at the call
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: the rejection at the call [the audit's probe c07: the result of "memset" (a `void *`) converted to `unsigned char *`: a pointer to plain `char` is the only conversion read]
#include <cstring>
#include <cerastes.h>
#include <cstddef>

void f()
{
  char a[4];
  unsigned char *q = reinterpret_cast<unsigned char *>(std::memset(a, 0, 4));  // <- here
  (void)q;
}
