#include <cerastes.h>
#include <stddef.h>


void poke(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns(**pp) && *pp == cerastes_old(*pp));

int work(int k)
    CERASTES_REQUIRES(k == 0)
{
  int b = 2;
  int *p = &b;
  (void)k;
  poke(&p);
  return b * 0;
}

int main(void)
{
  return work(0);
}
