// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a callee gives its share of the `const` member back in its `ensures`: the caller lends the structure under `owns(*p)` afterwards
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it: it gives the share back.
void keep(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));
static void bump(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->count < 100)
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id))
{
  p->count = 0;
}
int main(void)
{
  struct item a = {1, 2};
  keep(&a); bump(&a);
  return 0;
}
