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

static int f3(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 3)
{
  return x + 3;
}

static int f4(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 4)
{
  return x + 4;
}

static int f5(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 5)
{
  return x + 5;
}

static int f6(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 6)
{
  return x + 6;
}

static int f7(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 7)
{
  return x + 7;
}

static int f8(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 8)
{
  return x + 8;
}

static int f9(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 9)
{
  return x + 9;
}

static int f10(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 10)
{
  return x + 10;
}

static int f11(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 11)
{
  return x + 11;
}

static int f12(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 12)
{
  return x + 12;
}

static int f13(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 13)
{
  return x + 13;
}

static int f14(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 14)
{
  return x + 14;
}

static int f15(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 15)
{
  return x + 15;
}

static int f16(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 16)
{
  return x + 16;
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
  if (fp == 3) {
    return f3(x);
  }
  if (fp == 4) {
    return f4(x);
  }
  if (fp == 5) {
    return f5(x);
  }
  if (fp == 6) {
    return f6(x);
  }
  if (fp == 7) {
    return f7(x);
  }
  if (fp == 8) {
    return f8(x);
  }
  if (fp == 9) {
    return f9(x);
  }
  if (fp == 10) {
    return f10(x);
  }
  if (fp == 11) {
    return f11(x);
  }
  if (fp == 12) {
    return f12(x);
  }
  if (fp == 13) {
    return f13(x);
  }
  if (fp == 14) {
    return f14(x);
  }
  if (fp == 15) {
    return f15(x);
  }
  if (fp == 16) {
    return f16(x);
  }
  return fnptr_ext_k(x, fp);
}

int at_lit(void)
    CERASTES_ENSURES(r, 5 <= r && r <= 200)
{
  const fp_t tab[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
  int r = fnptr_call_k(5, tab[15]);
  CERASTES_CHECK(5 <= r && r <= 200);
  return r;
}

int at_sym(int i)
    CERASTES_REQUIRES(0 <= i && i < 16)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
  const fp_t tab[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
  int r = 5;
  {
    r = fnptr_call_k(5, tab[i]);
  }
  return r;
}

int in_loop(void)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
  const fp_t tab[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
  int r = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 16 && 0 <= r && r <= 200)
  CERASTES_DECREASES(16 - i)
  while (i < 16) {
    r = fnptr_call_k(i, tab[i]);
    i++;
  }
  return r;
}
