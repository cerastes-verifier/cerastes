// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer that moves between two objects under `owns(*c)`, and two atoms on two different objects
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void of_moving(void)
{
  struct item a = {1, 0};
  struct item b = {2, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && (c == &a || c == &b) && 0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    c->count = i;
    c = c == &a ? &b : &a;
    i++;
  }
  CERASTES_CHECK(a.id == 1 && b.id == 2);
}

static void of_two(struct item *p, struct item *q, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q) && p->id == cerastes_old(p->id) && q->id == cerastes_old(q->id))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && cerastes_owns(*q) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p->count = i;
    q->count = i;
    i++;
  }
}

int main(void)
{
  struct item a = {3, 0};
  struct item b = {4, 0};
  of_moving();
  of_two(&a, &b, 2);
  CERASTES_CHECK(a.id == 3 && b.id == 4);
  return (a.id == 3 && b.id == 4) ? 0 : 1;
}
