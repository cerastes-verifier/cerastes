// CH2O, p.32 (2.5.8): undefined: the same through a function
#include <cerastes.h>
#include <stdlib.h>

int compare(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  return p == q;
}

int main(void)
{
  int x = 0;
  int y = 0;
  return compare(&x + 1, &y);
}
