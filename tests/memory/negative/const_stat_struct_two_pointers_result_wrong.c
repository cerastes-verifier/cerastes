// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_two_pointers_result.c
// Pins: outside `main`, the result of a function that ensures it is one of two members of two `const` structures: a claim that is false when the program runs
// Pre-registered from record 0078 items 5 and 6 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {5, 1};
static const struct point Q = {6, 2};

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
  const int *p = pick(&P.x, &Q.x, 3);
  int a = *p;
  CERASTES_CHECK(a == 6);  // <- here
  return a;
}

int main(void)
{
  return f() > 7;
}
