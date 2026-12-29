// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/const_mem_caller_share.c
// Pins: a caller whose share of the `const` member is kept by a callee cannot lend it under `owns(*p)`: the caller's `perm >= write / 2` row
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it: it keeps the share it is given.
void keep(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p));
static void bump(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->count < 100)
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id))
{
  p->count = 0;
}
int main(void)
{
  struct item a = {1, 2};
  keep(&a); bump(&a);  // <- here
  return 0;
}
