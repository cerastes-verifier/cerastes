#include <cerastes.h>
#include <stddef.h>

struct H {
  int *p;
  int n;
};

void poke(struct H *h)
    CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p))
    CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(*h->p) && h->p == cerastes_old(h->p))
{
  *h->p = 9;
}


int work(int k)
    CERASTES_REQUIRES(k == 0)
{
  int b = 2;
  struct H h = {&b, 0};
  (void)k;
  poke(&h);
  return b * 0;
}

int main(void)
{
  return work(0);
}
