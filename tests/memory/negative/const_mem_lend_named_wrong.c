// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/const_mem_lend_named.c
// Pins: the `const` member keeps its value, not another
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void bump(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(p->count) && cerastes_reads(p->id) && 0 <= p->count && p->count < 100)
    CERASTES_ENSURES(cerastes_owns(p->count) && cerastes_reads(p->id) && p->count == cerastes_old(p->count) + 1)
{
  p->count++;
}

int main(void)
{
  struct item a = {1, 2};
  bump(&a);
  CERASTES_CHECK(a.id == 2 && a.count == 3);  // <- here
  if (a.id != 1 || a.count != 3) {
    return 1;
  }
  return 0;  // end
}
