// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `struct item b = a;` and `= *p`: the copy has its own `const` member, frozen with the value of the source
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static int twice(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= p->id && p->id <= 100 && 0 <= p->count && p->count <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->id + p->count)
{
  struct item c = *p;
  CERASTES_CHECK(c.id == p->id && c.count == p->count);
  return c.id + c.count;
}

int main(void)
{
  struct item a = {1, 2};
  struct item b = a;
  b.count = 5;
  CERASTES_CHECK(b.id == 1 && a.count == 2);
  int t = twice(&b);
  CERASTES_CHECK(t == 6);
  if (t != 6 || a.count != 2 || b.id != 1) {
    return 1;
  }
  return 0;  // end
}
