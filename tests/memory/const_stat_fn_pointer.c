// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer to a `const` function pointer of static storage: read through, called through, lent to a `reads` parameter
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static unop const hook = inc;

static int is_inc(unop const *pf)
    CERASTES_REQUIRES(cerastes_reads(*pf))
    CERASTES_ENSURES(r, cerastes_reads(*pf) && r == (*pf == inc))
{
  return *pf == inc;
}

int holder(void)
    CERASTES_ENSURES(r, r == 1)
{
  return is_inc(&hook);
}

int main(void)
{
  unop const *pf = &hook;
  CERASTES_CHECK(*pf == inc && *pf != dec);
  int a = (*pf)(1);
  int b = holder();
  int c = is_inc(&hook);
  int d = dec(1);
  CERASTES_CHECK(b == 1 && c == 1);
  (void)a;
  (void)d;
  (void)(b + c);
  return 0;
}
