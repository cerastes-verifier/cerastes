// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 10 (F2): `cerastes_reads(*t)` of a structure in both clauses beside a `pure` application over a parameter's range in both (an internal error before Part F2's lowering: a structure holder states no fact that it is kept, as a structure range states none); the structure's value and the array's are still the caller's after the call
// The program of il-analyst-l3's reproducer (M4.5e3 session 4), widened by the caller
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int x;
};

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

int held(const struct table *t, const int *a)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_reads_range(a, 4) && first(a, 4) > 0)
    CERASTES_ENSURES(r, cerastes_reads(*t) && cerastes_reads_range(a, 4) && first(a, 4) > 0 && r == t->x)
{
  (void)a;
  return t->x;
}

void use(void)
{
  struct table t = {4, 7};
  int a[4] = {1, 2, 3, 4};
  int r = held(&t, a);
  CERASTES_CHECK(r == 7);
  CERASTES_CHECK(t.x == 7 && a[0] == 1);
  (void)r;
}
