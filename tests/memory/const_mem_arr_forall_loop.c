// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `cerastes_forall` in a loop invariant over a local and over a global array of structures with a `const` member (question 1558)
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

static void of_global(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_forall(pos_id, g, 2))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(pos_id, g, 2))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(pos_id, g, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    g[i].count = i;
    i++;
  }
}

int main(void)
{
  struct item a[2] = {{3, 0}, {4, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(pos_id, a, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    a[i].count = i;
    i++;
  }
  of_global();
  int k = a[0].count;
  return (k >= 0 && g[0].count >= 0) ? 0 : 1;
}
