// expect: rejected cerastes-byte_range @ L18
// mode: c23, c++20
// twin: tests/memory/const_mem_array.c
// Pins: `memset` over a `const int` array member (a byte range is over plain `char`)
// Pre-registered from record 0078 item 10 (Part M), before any run: `int *` is no byte range (record 0075 item 12)
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

struct rec {
  const int tag[4];
  int n;
};

int f(void)
{
  struct rec r = {{1, 2, 3, 4}, 0};
  memset((int *)r.tag, 0, sizeof r.tag);  // <- here
  return r.n;
}
