// expect: verified
// expect: native-ok
// c-only: C++ on the heap stays refused (record 0078 item 10)
// Pins: C: a contract without a body that names the block needs no clause
// Pre-registered from record 0078 item 10 and question 1549, before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it: it may write every member, the block's holder knows nothing of the values afterwards.
void reset(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns_block(p));

int main(void)
{
  struct item *p = (struct item *)calloc(1, sizeof(struct item));
  if (p == NULL) {
    return 0;
  }
  reset(p);
  int id = p->id;
  CERASTES_CHECK(id == id + 0);
  (void)id;
  free(p);
  return 0;  // end
}
