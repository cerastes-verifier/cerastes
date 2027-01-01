#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct S {
  int a;
  int b;
  int c;
};

struct H {
  int *p;
  int n;
};

void poke(struct H *h)
    CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p))
    CERASTES_ENSURES(cerastes_owns(*h) && h->p == cerastes_old(h->p) && cerastes_owns(*h->p))
{
  h->n = 1;
  *h->p = 9;
}

typedef void cb_t(struct H *h)
    CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p))
    CERASTES_ENSURES(cerastes_owns(*h) && h->p == cerastes_old(h->p) && cerastes_owns(*h->p));

int work(cb_t *f)
    CERASTES_REQUIRES(f != NULL)
{
  struct S s = {1, 2, 3};
  int t[2] = {4, 5};
  struct H h = {&s.b, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && h.p == &s.b && t[1] == 5)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    f(&h);
    i = i + 1;
  }
  return 1 / (t[1] == 5) - 1;
}

int main(void)
{
  return work(poke);
}
