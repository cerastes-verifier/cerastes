// expect: error check @ L43
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_heap_keeps.c
// Pins: after the `owns_block` callee the member has its new value
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct item {
  const int id;
  int count;
};

static void bump(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= p->count && p->count < 100)
    CERASTES_ENSURES(cerastes_owns(*p) && p->count == cerastes_old(p->count) + 1)
{
  p->count++;
}

static void rename_item(struct item *p, int id)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns_block(p) && p->id == id)
{
  *(int *)&p->id = id;
}

int main(void)
{
  struct item *p = (struct item *)malloc(sizeof(struct item));
  if (p == NULL) {
    return 0;
  }
  *(int *)&p->id = 7;
  p->count = 1;
  bump(p);
  int id = p->id;
  int count = p->count;
  CERASTES_CHECK(id == 7 && count == 2);
  rename_item(p, 9);
  int later = p->id;
  CERASTES_CHECK(later == 7);  // <- here
  free(p);
  if (id != 7 || count != 2 || later != 9) {
    return 1;
  }
  return 0;  // end
}
