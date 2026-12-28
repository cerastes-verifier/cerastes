// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 items 6 and 10 (F2): an array member of scalars as the argument of a pure function applied in requires and ensures, the callee with its own reads_range: `applied` is F-3's row of struct_array_reject_annotations.c, now a positive; `total` states the sum of a table's array and proves it by a loop over the member; `use` gives the callee's requires at a call
// Pre-registered from record 0082 items 6 and 10 (F2), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1];
}

void applied(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t) && first(t->val, 4) <= 1000)
    CERASTES_ENSURES(cerastes_owns(*t))
{
  (void)t;
}

int head(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && first(t->val, 4) >= 0)
    CERASTES_ENSURES(r, cerastes_reads(*t) && r == first(t->val, 4) && r >= 0)
{
  return t->val[0];
}

long long total(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t))
    CERASTES_ENSURES(r, cerastes_reads(*t) && r == sum_to(t->val, 4))
{
  long long s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && s == sum_to(t->val, i))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    s = s + t->val[i];
    i = i + 1;
  }
  return s;
}

int use(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(r, cerastes_owns(*t) && r == 3)
{
  t->val[0] = 3;
  return head(t);
}
