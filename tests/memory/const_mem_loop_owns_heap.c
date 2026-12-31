// expect: verified
// expect: native-ok
// c-only: C++ on the heap stays refused (record 0078 item 10)
// Pins: C: the owner of a heap block keeps `write` in the body of a loop under `owns(*p)` and writes the `const` member through a cast (1555)
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct item {
  const int id;
  int count;
};

int main(void)
{
  struct item *p = (struct item *)malloc(sizeof(struct item));
  if (p == NULL) {
    return 0;
  }
  *(int *)&p->id = 0;
  p->count = 0;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= 3 && p->id == i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *(int *)&p->id = i + 1;
    i++;
  }
  CERASTES_CHECK(p->id == 3);
  free(p);
  return 0;
}
