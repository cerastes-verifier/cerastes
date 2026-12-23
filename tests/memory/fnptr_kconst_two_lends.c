// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 749 (Audit K, S1): one `const` table lent twice in one full expression (two callees in one comparison, two arguments of one call): afterwards the holders still know its elements
// Written from record 0076 item 10's last point after question 749's code; an outcome is a prediction (frozen q1 exits 3 on it, "cerastes bug"; being fixed)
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

static unop const table[2] = {inc, dec};

static int rd(unop const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0] != NULL;
}

static int run(unop const *t, int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  (void)n;
  if (t[i] != NULL)
  {
    return t[i](x);
  }
  return x;
}

static int holder(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  return table[i] != NULL;
}

static int three(int a, int b, int c)
{
  return a == b && b == c;
}

static int lends_in_a_function(int x)
{
  return run(table, 2, 0, x) == run(table, 2, 1, x);
}

int main(void)
{
  int a = (rd(table) == 1) == ((rd(table) == 2) == (holder(1) == 3));
  int b = three(rd(table), rd(table), 1);
  unop const *p = table;
  CERASTES_CHECK(p[0] == inc);
  CERASTES_CHECK(p[1] == dec);
  int r = holder(0);
  return a == b && p[r != 0 ? 1 : 0](1) == lends_in_a_function(1);
}
