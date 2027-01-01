#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void bad(int n)
    CERASTES_ENSURES(false)
    CERASTES_DECREASES(n)
{
  bad(n - 1);
})
int idx(void)
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  CERASTES_GHOST(bad(0));
  return 5;
}

int main(void)
{
  int a[2] = {0, 0};
  return a[idx()];
}
