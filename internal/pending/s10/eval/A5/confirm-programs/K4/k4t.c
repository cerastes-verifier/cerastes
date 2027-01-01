#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct S {
  int a;
  int b;
};

struct H {
  int *p;
  int n;
};

void bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 9;
}

void setn(int n, int a[])
    CERASTES_REQUIRES(0 <= n && n <= 3 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  if (n == 3) {
    a[1] = 9;
  }
}

int peek(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

typedef void cb_t(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

int work(void)
    CERASTES_REQUIRES(true)
{
  int c[4] = {1, 2, 3, 4};
  int *q = c;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && q == c && c[3] == 4)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    setn(3, q);
    i = i + 1;
  }
  return 1 / (c[3] == 4) - 1;
}

int main(void)
{
  return work();
}
