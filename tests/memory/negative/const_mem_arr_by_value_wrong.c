// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_by_value.c
// Pins: a value of an element's `id` that nothing says about a by-value parameter's copy
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

struct shelf {
  struct item stock[2];
  int n;
};

static int of_copy(struct shelf s)
    CERASTES_ENSURES(r, r == s.n)
{
  struct shelf t = s;
  CERASTES_CHECK(t.stock[1].id == 3);  // <- here
  return t.n;
}

int main(void)
{
  struct shelf s = {{{1, 2}, {3, 4}}, 5};
  return of_copy(s) == 5 ? 0 : 1;
}
