#include <cerastes.h>

static int call(int x, int fp)
    CERASTES_REQUIRES(0 <= x && x <= 100 && fp != 0)
    CERASTES_ENSURES(r, x <= r && r <= 200)
{
  return x;
}

int at_lit(void)
    CERASTES_ENSURES(r, 5 <= r && r <= 200)
{
  const int tab[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
  int r = call(5, tab[15]);
  return r;
}

int at_sym(int i)
    CERASTES_REQUIRES(0 <= i && i < 16)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
  const int tab[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
  int r = 5;
  {
    r = call(5, tab[i]);
  }
  return r;
}

int in_loop(void)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
  const int tab[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
  int r = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 16 && 0 <= r && r <= 200)
  CERASTES_DECREASES(16 - i)
  while (i < 16) {
    r = call(i, tab[i]);
    i++;
  }
  return r;
}
