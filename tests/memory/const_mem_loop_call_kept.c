// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the same with `p->id == cerastes_old(p->id)` and the value in the invariant
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void clear(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->count == 0 && p->id == cerastes_old(p->id))
{
  p->count = 0;
}

int main(void)
{
  struct item s = {1, 5};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && s.id == 1)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    clear(&s);
    i++;
  }
  CERASTES_CHECK(s.id == 1);
  return s.count > 100;  // end
}
