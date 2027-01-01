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
  struct S s = {1, 2};
  int *q = &s.a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int v = peek(&s.a);
    (void)v;
    if (i == 2) {
      *q = 9;
    }
    i = i + 1;
  }
  return 1 / (s.a == 1) - 1;
}

int main(void)
{
  return work();
}
