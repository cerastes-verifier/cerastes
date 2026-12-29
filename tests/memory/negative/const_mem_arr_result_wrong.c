// expect: error check @ L30
// c-only: C++ refuses a returned structure with a nested `const` member (an older limit, not of this form)
// twin: tests/memory/const_mem_arr_result.c
// Pins: the caller of a by-value result knows of an element's `id` only what the contract says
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

static struct shelf pass(struct shelf s)
    CERASTES_ENSURES(r, r.n == s.n)
{
  struct shelf t = s;
  return t;
}

int main(void)
{
  struct shelf s = {{{1, 2}, {3, 4}}, 5};
  struct shelf r = pass(s);
  CERASTES_CHECK(r.stock[1].id == 3);  // <- here
  return 0;
}
