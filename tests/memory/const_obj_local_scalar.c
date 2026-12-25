// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: a `const` scalar, a `const` pointer and a `const` function pointer whose addresses are taken are frozen after their initializers, lent to `reads` callees and read by name and through pointers
// Pre-registered from record 0078 item 2 (Part L), before any run: verified in both modes
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int through(int *const *pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_reads(**pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && cerastes_reads(**pp) && r == **pp)
{
  return **pp;
}

static int is_inc(unop const *pf)
    CERASTES_REQUIRES(cerastes_reads(*pf))
    CERASTES_ENSURES(r, cerastes_reads(*pf) && r == (*pf == inc))
{
  return *pf == inc;
}

int use(void)
    CERASTES_ENSURES(r, r == 13)
{
  int x = 5;
  const int k = 7;
  int *const q = &x;
  unop const fp = inc;
  int a = get(&k);
  int b = through(&q);
  int c = is_inc(&fp);
  CERASTES_CHECK(k == 7 && *q == 5);
  return a + b + c;
}
