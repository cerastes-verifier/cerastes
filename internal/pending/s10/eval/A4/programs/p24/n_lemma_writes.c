#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void setz(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 0)
{
  *p = 0;
})
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  int x = 5;
  CERASTES_GHOST(setz(&x));
  return x;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
