// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const` structure of 4 leaves: a holder, behind a loop, behind a lend and `main` verify
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct s {
  int m0;
  int m1;
  int m2;
  int m3;
};

static const struct s S = {1, 2, 3, 4};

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
    CERASTES_ENSURES(r, r == 12)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && s == 4 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += S.m3;
    i++;
  }
  return s;
}

int lent(void)
    CERASTES_ENSURES(r, r == 4)
{
  int v = get(&S.m3);
  return v;
}

int main(void)
{
  int a = holder();
  int b = looped();
  int c = lent();
  CERASTES_CHECK(a == 1 && b == 12 && c == 4);
  return (a - 1) + (b - 12) + (c - 4);
}
