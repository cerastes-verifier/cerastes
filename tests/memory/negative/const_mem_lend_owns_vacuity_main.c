// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/const_mem_lend_owns.c
// Pins: `check(false)` at the end of `main`: nothing inconsistent stands in the caller
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void bump(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= p->count && p->count < 100)
    CERASTES_ENSURES(cerastes_owns(*p) && p->count == cerastes_old(p->count) + 1 && p->id == cerastes_old(p->id))
{
  p->count++;
}

int main(void)
{
  struct item a = {1, 2};
  bump(&a);
  CERASTES_CHECK(a.id == 1 && a.count == 3);
  if (a.id != 1 || a.count != 3) {
    return 1;
  }
  CERASTES_CHECK(false);  // <- here
  return 0;  // end
}
