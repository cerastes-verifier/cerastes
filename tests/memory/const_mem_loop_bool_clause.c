// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a clause that restates only the truth value of the `const` member keeps no value row, and the loop verifies
// Pre-registered from record 0078 item 10 and question 1549, before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>

struct item {
  const int id;
  int count;
};

static void f(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && (bool)p->id == (bool)cerastes_old(p->id))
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
    f(&s);
    i++;
  }
  return 0;  // end
}
