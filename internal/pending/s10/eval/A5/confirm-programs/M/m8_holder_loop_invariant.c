#include <cerastes.h>

void poke(int **h)
    CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(**h))
    CERASTES_ENSURES(cerastes_owns(*h) && *h == cerastes_old(*h) && cerastes_owns(**h))
{
  **h = 9;
}

int main(void)
{
  int b = 2;
  int *p = &b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && p == &b)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    poke(&p);
    i = i + 1;
  }
  return b * 0;
}
