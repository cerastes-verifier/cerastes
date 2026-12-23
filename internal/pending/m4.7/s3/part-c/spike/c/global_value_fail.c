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

static fp_t g = 1;
fp_t e;
fp_t e2 = 2;

int use(void)
    CERASTES_REQUIRES(cerastes_reads(g) && g != 0)
    CERASTES_ENSURES(r, cerastes_reads(g) && 1 <= r && r <= 200)
{
  return fnptr_call_k(1, g);
}

int main(void)
{
  int r = fnptr_call_k(1, g);
  CERASTES_CHECK(1 <= r && r <= 200);
  CERASTES_CHECK(g == 1);
  r = use();
  r = fnptr_call_k(1, e2);
  if (e != 0) {
    r = fnptr_call_k(1, e);
  }
  CERASTES_CHECK(r == 2);
  (void)r;
  return 0;
}
