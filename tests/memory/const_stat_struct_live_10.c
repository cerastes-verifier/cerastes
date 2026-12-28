// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const` structure of 10 leaves: a holder, behind a loop, behind a lend and `main` verify
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct s {
  int m0;
  int m1;
  int m2;
  int m3;
  int m4;
  int m5;
  int m6;
  int m7;
  int m8;
  int m9;
};

static const struct s S = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int holder(void)
    CERASTES_ENSURES(r, r == 1)
{
  return S.m0;
}

int looped(void)
    CERASTES_ENSURES(r, r == 30)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && s == 10 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += S.m9;
    i++;
  }
  return s;
}

int lent(void)
    CERASTES_ENSURES(r, r == 10)
{
  int v = get(&S.m9);
  return v;
}

int main(void)
{
  int a = holder();
  int b = looped();
  int c = lent();
  CERASTES_CHECK(a == 1 && b == 30 && c == 10);
  return (a - 1) + (b - 30) + (c - 10);
}
