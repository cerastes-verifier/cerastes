// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1548: a bodiless getter `r == cerastes_old(p->id)` under `owns(*p)` reads the old value only
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it.
int get_id(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == cerastes_old(p->id) && p->id == cerastes_old(p->id));

int main(void)
{
  struct item a = {1, 2};
  int r = get_id(&a);
  CERASTES_CHECK(r == 1);
  (void)r;
  return 0;  // end
}
