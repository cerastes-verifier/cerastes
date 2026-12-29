// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_const_whole.c
// Pins: a local array that is `const` as a whole is at the half in every leaf: `owns_range` asks `write` of `count`
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static void set(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  p[0].count = 5;
}

int main(void)
{
  const struct item c[2] = {{1, 2}, {3, 4}};
  set((struct item *)c);  // <- here
  return 0;
}
