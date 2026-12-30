// expect: error permission @ L30
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_loop_owns_array_heap.c
// Pins: a heap block with a `const` array member: a callee keeps a share of the elements in the body of the loop
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
// The back edge is reported at the loop body's closing brace (the line was set after the first run)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct rec {
  const int tag[2];
  long n;
};

// Another unit defines it: it keeps the share it is given.
void keep(const struct rec *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

void f(struct rec *p, int n)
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
