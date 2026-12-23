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

int apply(fp_t *pp, int x)
    CERASTES_REQUIRES(cerastes_reads(*pp) && *pp != 0 && 0 <= x && x <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*pp) && x <= r && r <= 200)
{
  return fnptr_call_k(x, *pp);
}

void set_cb(fp_t *pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == 1)
{
  *pp = 1;
}

int main(void)
{
  fp_t f = 0;
  set_cb(&f);
  CERASTES_CHECK(f == 2);
  int r = apply(&f, 1);
  CERASTES_CHECK(1 <= r && r <= 200);
  CERASTES_CHECK(f == 1);
  (void)r;
  return 0;
}
