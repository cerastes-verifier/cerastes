// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_getter.c
// Pins: the result is the old value
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it.
int get_id(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == cerastes_old(p->id) && p->id == cerastes_old(p->id));

int main(void)
{
  struct item a = {1, 2};
  int r = get_id(&a);
  CERASTES_CHECK(r == 2);  // <- here
  (void)r;
  return 0;  // end
}
