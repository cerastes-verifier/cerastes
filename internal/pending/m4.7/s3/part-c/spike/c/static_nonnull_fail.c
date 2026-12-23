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

static int run(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
  static fp_t h;
  if (x == 0) {
    h = 1;
  }
  int r = fnptr_call_k(x, h);
  return r;
}

static int run2(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
  static fp_t h = 2;
  int r = 0;
  if (h != 0) {
    r = fnptr_call_k(x, h);
  }
  return r;
}

int main(void)
{
  int r = run(1);
  r = run2(1);
  r = run(2);
  (void)r;
  return 0;
}
