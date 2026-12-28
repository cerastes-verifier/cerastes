// expect: error invalid-free @ L28
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_heap.c
// Pins: a callee keeps a share of the heap structure, so `free`, which asks `write` of every leaf, fails
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it: it keeps the share it is given.
void keep(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int f(void)
{
  struct item *p = (struct item *)malloc(sizeof(struct item));
  if (p == NULL) {
    return 0;
  }
  *(int *)&p->id = 7;
  p->count = 1;
  keep(p);
  free(p);  // <- here
  return 0;
}
