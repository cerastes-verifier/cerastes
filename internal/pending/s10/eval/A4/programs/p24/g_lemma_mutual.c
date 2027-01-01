#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lb(int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_ENSURES(false)
    CERASTES_DECREASES(n);)
CERASTES_LEMMA(void la(int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_ENSURES(false)
    CERASTES_DECREASES(n)
{
  lb(n);
})
CERASTES_LEMMA(void lb(int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_ENSURES(false)
    CERASTES_DECREASES(n)
{
  la(n);
})
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  CERASTES_GHOST(la(0));
  return 5;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
