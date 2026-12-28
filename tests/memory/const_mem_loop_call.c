// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop that lends the local under `owns(*p)` at each iteration: the loop carries the const share of `id`
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void clear(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->count == 0)
{
  p->count = 0;
}

int main(void)
{
  struct item s = {1, 5};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    clear(&s);
    i++;
  }
  return s.count > 100;  // end
}
