// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/const_mem_lend_member.c
// Pins: `check(false)` at the end of `main`: nothing inconsistent stands in the caller
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void reset(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(p->count))
    CERASTES_ENSURES(cerastes_owns(p->count) && p->count == 0)
{
  p->count = 0;
}

int main(void)
{
  struct item a = {1, 2};
  reset(&a);
  CERASTES_CHECK(a.id == 1 && a.count == 0);
  if (a.id != 1 || a.count != 0) {
    return 1;
  }
  CERASTES_CHECK(false);  // <- here
  return 0;  // end
}
