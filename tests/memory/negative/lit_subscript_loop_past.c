// expect: error out-of-bounds @ L14
// expect: error permission @ L14
// mode: c23, c++20
// twin: tests/memory/lit_subscript_loop.c
// Pins: the invariant n <= 14 lets the loop condition read "Hello, world!"[14]: the bound row fails at the condition (permission may fail with it). Calibrated against part-c-vir.md 1.1: the bound row is provable only for 0 <= i < size and the permission is held only on the block's cells, so both rows fail at the read; whether the run reports both or only the first is UNCERTAIN
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: out-of-bounds and permission at the marked line
#include <cerastes.h>
#include <stddef.h>
size_t hello_length(void)
{
  size_t n = 0;
  CERASTES_INVARIANT(n <= 14)
  CERASTES_DECREASES(14 - n)
  while ("Hello, world!"[n] != 0) {  // <- here
    n++;
  }
  return n;
}
