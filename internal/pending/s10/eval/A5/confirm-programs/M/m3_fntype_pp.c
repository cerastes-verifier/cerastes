#include <cerastes.h>
#include <stddef.h>

void poke(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns(**pp) && *pp == cerastes_old(*pp))
{
  **pp = 9;
}

typedef void cb_t(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns(**pp) && *pp == cerastes_old(*pp));

int work(cb_t *f)
    CERASTES_REQUIRES(f != NULL)
{
  int b = 2;
  int *p = &b;
  f(&p);
  return b * 0;
}

int main(void)
{
  return work(poke);
}
