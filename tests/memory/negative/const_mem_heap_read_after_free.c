// expect: error permission @ L32
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_heap.c
// Pins: a read of the `const` member of a heap block after `free(p)` is refused as a mutable member's read is (audit ML)
// Pre-registered from record 0078 item 10 (Part M); the category as the first run gave it, the same as for a mutable member
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct item {
  const int id;
  int count;
};

static void use(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= p->count && p->count < 100)
    CERASTES_ENSURES(cerastes_owns(*p) && p->count == cerastes_old(p->count) + 1 && p->id == cerastes_old(p->id))
{
  p->count++;
}

int main(void)
{
  struct item *p = (struct item *)malloc(sizeof(struct item));
  if (p == NULL) {
    return 0;
  }
  *(int *)&p->id = 7;
  p->count = 1;
  use(p);
  free(p);
  int late = p->id;  // <- here
  return late;
}
