// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `&s` lent under `reads(*p)`, twice, with the other member written between
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static int total(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= p->id && p->id <= 100 && 0 <= p->count && p->count <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->id + p->count)
{
  return p->id + p->count;
}

int main(void)
{
  struct item a = {1, 2};
  int t = total(&a);
  a.count = 5;
  int u = total(&a);
  CERASTES_CHECK(t == 3 && u == 6 && a.id == 1);
  if (t != 3 || u != 6 || a.id != 1) {
    return 1;
  }
  return 0;  // end
}
