#include <cerastes.h>

CERASTES_LEMMA(void bad(unsigned n)
    CERASTES_ENSURES(n > 4000000000u && n < 5u)
    CERASTES_DECREASES(n)
{
  bad(n - 1u);
})

int main(void)
{
  int x = 3;
  CERASTES_GHOST(bad(3u));
  CERASTES_CHECK(x == 4);
  return 0;
}
