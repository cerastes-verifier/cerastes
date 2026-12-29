// expect: error check @ L37
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_forall_old.c
// Pins: the quantifier keeps every `id` but that of the sold element, whose value the caller then claims
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

CERASTES_PURE bool id_kept(int k, const struct item *p, int n, int i)
{
  return !(0 <= k && k < n && k != i) || p[k].id == cerastes_old(p[k].id);
}

CERASTES_PURE bool others_kept(int k, const struct item *p, int n, int i)
{
  return !(0 <= k && k < n && k != i) || p[k].count == cerastes_old(p[k].count);
}

static void sell(struct item *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n && p[i].count > 0)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[i].count == cerastes_old(p[i].count) - 1)
    CERASTES_ENSURES(cerastes_forall(id_kept, p, n, i) && cerastes_forall(others_kept, p, n, i))
{
  (void)n;
  p[i].count--;
}

int main(void)
{
  struct item stock[3] = {{10, 5}, {11, 5}, {12, 5}};
  sell(stock, 3, 1);
  CERASTES_CHECK(stock[0].id == 10 && stock[2].id == 12 && stock[2].count == 5 && stock[1].count == 4);
  CERASTES_CHECK(stock[1].id == 11);  // <- here
  return 0;
}
