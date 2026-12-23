#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef unsigned long long fp_t;

static int f1(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

static int f2(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 2)
{
  return x + 2;
}

int fnptr_ext_k(int x, fp_t fp)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, x <= r && r <= 200);

int fnptr_call_k(int x, fp_t fp)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_ENSURES(r, x <= r && r <= 200)
{
  if (fp == 1) {
    return f1(x);
  }
  if (fp == 2) {
    return f2(x);
  }
  return fnptr_ext_k(x, fp);
}

int at_lit(void)
    CERASTES_ENSURES(r, 5 <= r && r <= 200)
{
  const fp_t tab[2] = {1, 2};
  int r = fnptr_call_k(5, tab[1]);
  CERASTES_CHECK(5 <= r && r <= 200);
  return r;
}

int at_sym(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
  const fp_t tab[2] = {1, 2};
  int r = 5;
  {
    r = fnptr_call_k(5, tab[i]);
  }
  return r;
}

int in_loop(void)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
  const fp_t tab[2] = {1, 2};
  int r = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && 0 <= r && r <= 200)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    r = fnptr_call_k(i, tab[i]);
    i++;
  }
  return r;
}
