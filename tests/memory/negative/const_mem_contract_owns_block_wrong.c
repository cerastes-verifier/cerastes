// expect: error check @ L28
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_contract_owns_block.c
// Pins: after `owns_block` the `const` member is unknown, so the owner keeps no old value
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
  CERASTES_CHECK(id == 0);  // <- here
  (void)id;
  free(p);
  return 0;  // end
}
