// Twin: assert false after the trusted method (its ensures is not vacuous). Fails: that check.
// The dispatcher of record 0076 item 5 written as plain C over an int in place of the pointer.
// K = int (*)(int): requires 0 <= x <= 100, ensures x <= r <= 200.
#include <cerastes.h>

int f_inc(int x)
    CERASTES_REQUIRES(0 <= x && x <= 1000)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

int f_dbl(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x * 2)
{
  return x * 2;
}

int fnptr_ext_k(int x, int fp)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, x <= r && r <= 200);

int fnptr_call_k(int x, int fp)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_ENSURES(r, x <= r && r <= 200)
{
  if (fp == 1) {
    return f_inc(x);
  }
  if (fp == 2) {
    return f_dbl(x);
  }
  int e = fnptr_ext_k(x, fp);
  CERASTES_CHECK(false);
  return e;
}

int caller(int fp, int x)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, x <= r && r <= 200)
{
  return fnptr_call_k(x, fp);
}
