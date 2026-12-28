// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/const_mem_const_object.c
// Pins: a store into the `const` member of the `static const` structure
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static const struct item g = {3, 4};

static int total(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= p->id && p->id <= 100 && 0 <= p->count && p->count <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->id + p->count)
{
  return p->id + p->count;
}

int main(void)
{
  const struct item c = {1, 2};
  const int *w = &g.id;
  *(int *)w = 3;  // <- here
  int t = total(&c);
  int u = total(&g);
  CERASTES_CHECK(t == 3 && u == 7 && c.id == 1 && g.count == 4);
  if (t != 3 || u != 7 || c.id != 1 || g.count != 4) {
    return 1;
  }
  return 0;  // end
}
