// expect: error permission @ L29
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_loop_owns_two.c
// Pins: C: the pointer moves from a heap block to a local: the amount taken from the block at the entry is asked of the local, which holds only the half
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
// The back edge is reported at the loop body's closing brace (the line was set after the first run)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct item {
  const int id;
  int count;
};

static void f(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  struct item a = {1, 0};
  struct item *c = p;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && (c == p || c == &a) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->count = i;
    c = i % 2 ? p : &a;
    i++;
  }  // <- here
}

int main(void)
{
  struct item *p = (struct item *)malloc(sizeof(struct item));
  if (p == NULL) {
    return 0;
  }
  *(int *)&p->id = 4;
  p->count = 0;
  f(p, 2);
  free(p);
  return 0;
}
