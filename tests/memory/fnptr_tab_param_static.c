// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 8 and 21: an implementer with a `static` local reached through the table: the caller of the table's type and its callers hold the local's atom
// Written at session 6 after Part T's code; the program or its expectation was corrected after its first run (question 160)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int count_fn(void)
    CERASTES_ENSURES(r, r >= 0);

static int counted(void)
    CERASTES_ENSURES(r, r >= 0)
{
  static int n;
  if (0 <= n && n < INT_MAX) {
    n++;
  } else {
    n = 1;
  }
  return n;
}

static count_fn *const table[1] = {counted};

typedef int run_fn(count_fn *const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL)
    CERASTES_ENSURES(r, cerastes_reads_range(t, 1) && r >= 0);

static int run(count_fn *const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL)
    CERASTES_ENSURES(r, cerastes_reads_range(t, 1) && r >= 0)
{
  return t[0]();
}

int use(void)
{
  run_fn *v = run;
  int r = v(table);
  CERASTES_CHECK(r >= 0);
  return r;
}

int main(void)
{
  return use() == 0;
}
