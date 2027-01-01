#include <cerastes.h>

CERASTES_LEMMA(void bad(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(n < 0)
    CERASTES_DECREASES(n)
{
  if (n < 10) {
    bad(n + 1);
  } else {
    bad(n);
  }
})

int main(void)
{
  int x = 3;
  CERASTES_GHOST(bad(3));
  CERASTES_CHECK(x == 4);
  return 0;
}
