// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_two_pointers_result.c
// Pins: outside `main`, the result of a function that ensures it is one of its two arguments: a claim that is false when the program runs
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
  CERASTES_CHECK(a == 6);  // <- here
  return a;
}

int main(void)
{
  return f() > 7;
}
