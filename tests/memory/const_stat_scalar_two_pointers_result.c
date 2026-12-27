// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: outside `main`, the result of a function that ensures it is one of its two arguments (record 0078 item 4; Audit G1, should-fix 1)
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;
static const int L = 6;

static const int *pick(const int *a, const int *b, int n)
    CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b))
    CERASTES_ENSURES(r, cerastes_reads(*a) && cerastes_reads(*b) && (r == a || r == b))
{
  if (n > 0) {
    return a;
  }
  return b;
}

int f(void)
{
  const int *p = pick(&K, &L, 3);
  int a = *p;
  CERASTES_CHECK(a == 5 || a == 6);
  return a;
}

int main(void)
{
  return f() > 7;
}
