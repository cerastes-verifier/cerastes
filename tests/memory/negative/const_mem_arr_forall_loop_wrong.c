// expect: error invariant-entry @ L38
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_forall_loop.c
// Pins: a `cerastes_forall` over such a local array that does not hold on entry of the loop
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
  struct item a[2] = {{3, 0}, {0, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(pos_id, a, 2))  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    a[i].count = i;
    i++;
  }
  of_global();
  return (a[0].count >= 0 && g[0].count >= 0) ? 0 : 1;
}
