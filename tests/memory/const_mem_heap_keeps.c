// expect: verified
// expect: native-ok
// c-only: C++ on the heap stays refused (record 0078 item 10)
// Pins: C: a heap caller keeps half of the `const` member over `owns(*p)`, and a callee with `owns_block` writes it
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in C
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
  CERASTES_CHECK(later == 9);
  free(p);
  if (id != 7 || count != 2 || later != 9) {
    return 1;
  }
  return 0;  // end
}
