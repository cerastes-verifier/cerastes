// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a callee under `owns(*p)` calls a function that gives its share of the `const` member back, and returns the object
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
void f(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id))
{
  keep(p);
}
