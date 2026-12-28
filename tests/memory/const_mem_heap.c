// expect: verified
// expect: native-ok
// c-only: C++ on the heap stays refused (record 0078 item 10)
// Pins: C: a `malloc`ed structure with a `const` member is no `const` object: it is initialized through a written cast, lent to `owns(*p)` and freed
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in C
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
  int id = p->id;
  int count = p->count;
  CERASTES_CHECK(id == 7 && count == 2);
  free(p);
  if (id != 7 || count != 2) {
    return 1;
  }
  return 0;  // end
}
