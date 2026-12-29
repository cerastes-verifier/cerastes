// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop writes `count` and then reads `id`: a local, a global under `owns(g)` and a parameter's range, one array for each function
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static struct item g[3] = {{1, 0}, {2, 0}, {3, 0}};

static void local(void)
{
  struct item a[3] = {{1, 0}, {2, 0}, {3, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[i].count = i;
    i++;
  }
  CERASTES_CHECK(a[2].id == 3);
  int k = a[0].count;
  if (k < 0) { return; }
}

static void global(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g[1].id == cerastes_old(g[1].id))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    g[i].count = i;
    i++;
  }
}

static void fill(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 3)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[1].id == cerastes_old(p[1].id))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].count = i;
    i++;
  }
}

static void caller(void)
{
  struct item a[3] = {{1, 0}, {2, 0}, {3, 0}};
  fill(a, 3);
  CERASTES_CHECK(a[1].id == 2);
}

int main(void)
{
  local();
  global();
  caller();
  return g[0].count >= 0 ? 0 : 1;
}
