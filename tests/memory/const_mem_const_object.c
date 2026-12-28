// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a structure with a `const` member that is itself `const`, a local and a static, frozen or read-only as a whole
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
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
  int t = total(&c);
  int u = total(&g);
  CERASTES_CHECK(t == 3 && u == 7 && c.id == 1 && g.count == 4);
  if (t != 3 || u != 7 || c.id != 1 || g.count != 4) {
    return 1;
  }
  return 0;  // end
}
