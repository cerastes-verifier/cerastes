// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `owns_range`, `reads_range` and element atoms over such elements, lent from a local array and from a `const` one
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static void bump_all(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && p[0].count < 100 && p[1].count < 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0].id == cerastes_old(p[0].id) && p[1].id == cerastes_old(p[1].id))
{
  (void)n;
  p[0].count++;
  p[1].count++;
}

static int ids(const struct item *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n == 2 && p[0].id < 100 && p[1].id < 100 && 0 <= p[0].id && 0 <= p[1].id)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0].id + p[1].id)
{
  (void)n;
  return p[0].id + p[1].id;
}

static int first_id(const struct item *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n == 2)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0].id)
{
  (void)n;
  return p[0].id;
}

static void one(struct item *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_owns(p[i]))
    CERASTES_ENSURES(cerastes_owns(p[i]) && p[i].count == 4 && p[i].id == cerastes_old(p[i].id))
{
  p[i].count = 4;
}

static const struct item cg[2] = {{8, 1}, {9, 2}};

int main(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  bump_all(a, 2);
  one(a, 1);
  int s = ids(a, 2);
  int t = first_id(cg, 2);
  CERASTES_CHECK(s == 4 && t == 8 && a[1].count == 4 && a[1].id == 3);
  return (s == 4 && t == 8 && a[1].count == 4) ? 0 : 1;
}
