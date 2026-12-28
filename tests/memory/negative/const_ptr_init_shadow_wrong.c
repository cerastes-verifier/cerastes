// expect: error check @ L41
// expect: error check @ L52
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_shadow.c
// Pins: record 0078 item 11 (a): K's value is not read through a parameter or a local that shadows the pointer
// Pre-registered from record 0078 item 11 and audit P's programs, before this file's first run
// Corrected after the first run of the built code: the two checks stand in two functions (the first, failed and assumed, hid the second)
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a;
  int b;
};

static const int K[3] = {1, 2, 3};
static const struct S V = {1, 2};
static const int *const p = K;
static const struct S *const pv = &V;

static int cell_of(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int member_of(const struct S *pv)
    CERASTES_REQUIRES(cerastes_reads(*pv))
    CERASTES_ENSURES(r, cerastes_reads(*pv) && r == pv->b)
{
  return pv->b;
}

int local_of(void)
{
  int x = 5;
  {
    const int *p = &x;
    x = *p;
    CERASTES_CHECK(x == 1);  // <- here
  }
  return x;
}

int main(void)
{
  int x = 5;
  struct S t = {8, 9};
  int a = cell_of(&x);
  int b = member_of(&t);
  CERASTES_CHECK(a == 1 && b == 2);  // <- here
  return a + b + p[0] + pv->a - 16;
}
