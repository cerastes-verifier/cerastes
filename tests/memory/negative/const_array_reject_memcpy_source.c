// expect: rejected cerastes-byte_range @ L14
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: memcpy from a const array is not built (a byte-range routine's source is a pointer to plain char converted to void *; the folded decay is not peeled: the same refusal as for a mutable global array)
// Pre-registered from record 0075 item 11 (g) (D3) (Part C2), before any run: rejected cerastes-byte_range at the argument
#include <cerastes.h>
#include <stddef.h>
#include <string.h>
static const char K[4] = "abc";

int main(void)
{
  char d[4];
  memcpy(d, K, 4);  // <- here
  return d[0];
}
