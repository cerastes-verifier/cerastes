// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const` structure of 2 leaves: a holder, behind a loop, behind a lend and `main` verify
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct s {
  int m0;
  int m1;
};

static const struct s S = {1, 2};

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
    CERASTES_ENSURES(r, r == 6)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && s == 2 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += S.m1;
    i++;
  }
  return s;
}

int lent(void)
    CERASTES_ENSURES(r, r == 2)
{
  int v = get(&S.m1);
  return v;
}

int main(void)
{
  int a = holder();
  int b = looped();
  int c = lent();
  CERASTES_CHECK(a == 1 && b == 6 && c == 2);
  return (a - 1) + (b - 6) + (c - 2);
}
