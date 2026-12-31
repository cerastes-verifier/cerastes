// expect: error permission @ L29
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_loop_owns_block.c
// Pins: C: the owner of a heap block enters the loop with `write` of the `const` member, a callee keeps a share of it in the body, and the back edge loses it
// From record 0078 item 10, "A loop's written atom (Part W)": the amount taken at the entry is asked at every back edge (S15 session 7)
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it: it keeps the share it is given.
void keep(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

void f(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p->count = i;
    keep(p);
    i++;
  }  // <- here
}
