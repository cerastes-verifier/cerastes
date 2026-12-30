// expect: error permission @ L32
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_loop_owns_heap.c
// Pins: an entry at `write` whose body lends the block to a callee that keeps the half: the back edge loses it
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
// The back edge is reported at the loop body's closing brace (the line was set after the first run)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct item {
  const int id;
  const int tag;
};

static void keep(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  (void)p;
}

void f(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    keep(p);
    i++;
  }  // <- here
}
