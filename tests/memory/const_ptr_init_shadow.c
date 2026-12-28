// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 11 (a): a parameter or a local named like a `const` pointer to a block is itself, and the pointer of static storage still folds outside its scope
// Pre-registered from record 0078 item 11 and audit P's programs, before this file's first run
// Corrected after the first run of the built code: `(void)c;`: a variable that only a `check` reads draws a warning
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

int main(void)
{
  int x = 5;
  struct S t = {8, 9};
  int a = cell_of(&x);
  int b = member_of(&t);
  CERASTES_CHECK(a == 5 && b == 9);
  int c = 0;
  {
    const int *p = &x;
    c = *p;
    CERASTES_CHECK(c == 5);
  }
  return a + b + c + p[0] + pv->a - 21;
}
