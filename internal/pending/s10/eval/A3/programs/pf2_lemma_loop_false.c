#include <cerastes.h>

CERASTES_LEMMA(void bad(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(n < 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i)
  CERASTES_DECREASES(n - i)
  while (i != n + 1 || i == n + 1) {
    i = i + 0;
  }
})

int main(void)
{
  int x = 3;
  CERASTES_GHOST(bad(3));
  CERASTES_CHECK(x == 4);
  return 0;
}
