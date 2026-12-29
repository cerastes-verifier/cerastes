// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_ranges.c
// Pins: two ranges of one call that share an element: the mutable leaf cannot be held twice
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static void f(struct item *p, struct item *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_owns_range(q, 1))
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && cerastes_owns_range(q, 1))
{
  (void)p;
  (void)q;
}

int main(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  f(a, a + 1);  // <- here
  return 0;
}
