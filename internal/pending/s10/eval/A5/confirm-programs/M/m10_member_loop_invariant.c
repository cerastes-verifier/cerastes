#include <cerastes.h>

struct H {
  int *p;
  int n;
};

void poke(struct H *h)
    CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p))
    CERASTES_ENSURES(cerastes_owns(*h) && h->p == cerastes_old(h->p) && cerastes_owns(*h->p))
{
  *h->p = 9;
}

int main(void)
{
  int b = 2;
  struct H h = {&b, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && h.p == &b)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    poke(&h);
    i = i + 1;
  }
  return b * 0;
}
