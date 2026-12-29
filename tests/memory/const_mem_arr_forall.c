// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `cerastes_forall` over a range of such elements: a contract, a `check`, a loop invariant, a local and a global array (question 1558)
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

CERASTES_PURE bool pos_id(int i, const struct item *p, int n)
{
  return !(0 <= i && i < n) || p[i].id > 0;
}

static struct item g[2] = {{1, 0}, {2, 0}};

static int in_contract(const struct item *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(pos_id, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_forall(pos_id, p, n) && r > 0)
{
  CERASTES_CHECK(cerastes_forall(pos_id, p, n));
  (void)n;
  return p[0].id;
}

static void in_loop(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && n <= 8 && cerastes_forall(pos_id, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(pos_id, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(pos_id, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].count = i;
    i++;
  }
}

static void of_global(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(pos_id, g, 2))
    CERASTES_ENSURES(cerastes_reads(g))
{
  CERASTES_CHECK(cerastes_forall(pos_id, g, 2));
  int k = g[0].id;
  if (k == 0) { return; }
}

int main(void)
{
  struct item a[2] = {{3, 0}, {4, 0}};
  CERASTES_CHECK(cerastes_forall(pos_id, a, 2));
  int r = in_contract(a, 2);
  in_loop(a, 2);
  of_global();
  CERASTES_CHECK(r > 0);
  return (r > 0) ? 0 : 1;
}
