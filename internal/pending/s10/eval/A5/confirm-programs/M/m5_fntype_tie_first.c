#include <cerastes.h>
#include <stddef.h>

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

typedef void cb_t(struct H *h)
    CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p))
    CERASTES_ENSURES(cerastes_owns(*h) && h->p == cerastes_old(h->p) && cerastes_owns(*h->p));

int work(cb_t *f)
    CERASTES_REQUIRES(f != NULL)
{
  int b = 2;
  struct H h = {&b, 0};
  f(&h);
  return b * 0;
}

int main(void)
{
  return work(poke);
}
