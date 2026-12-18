// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_offset.c
// Pins: p = &"abc"[1]: p[0] is claimed to be 97 (the first byte of the whole literal)
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int from_offset(void)
    CERASTES_ENSURES(r, r == 97)
{
  const char *p = &"abc"[1];
  return p[0];  // <- here
}
