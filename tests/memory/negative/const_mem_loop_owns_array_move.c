// expect: error permission @ L28
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_loop_owns_array_heap.c
// Pins: C: the pointer moves from a heap block to a local, both with a `const` array member: the amount of the block, `write`, is asked of the local's elements, which hold the half
// From record 0078 item 10, "A loop's written atom (Part W)" (S15 session 7)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct rec {
  const int tag[2];
};

void f(struct rec *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  struct rec a = {{1, 2}};
  struct rec *c = p;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && (c == p || c == &a) && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    c = &a;
    if (c != NULL) {
      i++;
    }
  }  // <- here
}
