// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a read-only block of an all-`const` type lent through a pointer, its values restated (the way out of the exit 3 of audit-m2's issue 3)
// Pre-registered from record 0078 item 10 and question 1549, before any run
#include <cerastes.h>
#include <stddef.h>

struct allc {
  const int a;
  const int b;
};

static const struct allc g = {1, 2};

static void f(struct allc *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->a == cerastes_old(p->a) && p->b == cerastes_old(p->b))
{
  (void)p;
}

int main(void)
{
  struct allc *p = (struct allc *)&g;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    f(p);
    i++;
  }
  CERASTES_CHECK(p->a == 1);
  return 0;  // end
}
