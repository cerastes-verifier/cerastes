// expect: error division-by-zero @ L24
// expect: error division-by-zero @ L33
// expect: error division-by-zero @ L43
// mode: c23, c++20
// twin: tests/memory/forall_const_table_contract.c
// Pins: records 0078 item 7 and 0082: a contract that reads a `const` table's element beside a quantified bound of a parameter's range: neither that bound nor a bound of another table's element bounds the table's element
// Pre-registered from record 0078 item 7 and Audit J's m06.c (f2 to f4), before any run: division-by-zero at each of the three marked lines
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

static const struct P T[3] = {{0, 2}, {3, 4}, {5, 50}};
static const struct P V[3] = {{4, 2}, {3, 4}, {5, 50}};
int beside_param_bound(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(small_at, p, n) && 100 / T[0].x >= 0)  // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == T[1].x)
{
  (void)p;
  (void)n;
  return T[1].x;
}

int beside_other_table(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(small_at, p, n) && 1 <= V[0].x && V[0].x <= 10 && 100 / T[0].x >= 0)  // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == T[1].x)
{
  (void)p;
  (void)n;
  return T[1].x + V[1].x - V[1].x;
}

int in_the_result(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(small_at, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 100 / T[0].x >= 0)  // <- here
{
  (void)p;
  (void)n;
  return T[1].x;
}
