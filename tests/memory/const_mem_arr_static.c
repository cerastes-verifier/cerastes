// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `static` local and a global array: `main` knows the values; `owns(g)` of the whole array writes a `count`
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static struct item g[2] = {{1, 2}, {3, 4}};

static void bump(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g[0].count < 100)
    CERASTES_ENSURES(cerastes_owns(g) && g[0].count == cerastes_old(g[0].count) + 1 && g[0].id == cerastes_old(g[0].id) && g[1].id == cerastes_old(g[1].id))
{
  g[0].count++;
}

static int head(void)
    CERASTES_REQUIRES(cerastes_reads(g))
    CERASTES_ENSURES(r, cerastes_reads(g) && r == g[1].id)
{
  return g[1].id;
}

int main(void)
{
  static struct item s[2] = {{5, 6}, {7, 8}};
  int k = s[0].id;
  if (k == 0) { return 1; }
  CERASTES_CHECK(s[1].id == 7 && s[0].count == 6 && g[1].id == 3);
  bump();
  int h = head();
  CERASTES_CHECK(g[0].count == 3 && h == 3 && g[0].id == 1);
  return (g[0].count == 3 && h == 3) ? 0 : 1;
}
