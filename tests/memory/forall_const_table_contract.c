// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: records 0078 item 7 and 0082: a contract reads a `const` table beside a quantified bound of a parameter's range: the bound serves the parameter's element, and the contract's own bound serves the table's
// Pre-registered from record 0078 item 7 and Audit J's m06.c (f1, f5), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool small_at(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || (1 <= p[i].x && p[i].x <= 10);
}

static const struct P T[3] = {{2, 2}, {3, 4}, {5, 50}};

static int of_param(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(small_at, p, n) && 100 / p[0].x >= 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == T[1].x)
{
  (void)p;
  (void)n;
  return T[1].x;
}

static int of_table(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(small_at, p, n) && 1 <= T[0].x && T[0].x <= 10 && 100 / T[0].x >= 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 100 / T[0].x >= 0 && r == T[1].x)
{
  (void)p;
  (void)n;
  return T[1].x;
}

int main(void)
{
  struct P m[3] = {{1, 0}, {2, 0}, {3, 0}};
  int a = of_param(m, 3);
  int b = of_table(m, 3);
  CERASTES_CHECK(a == 3 && b == 3);
  return a + b - 6;
}
