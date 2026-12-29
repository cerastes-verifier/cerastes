// expect: error permission @ L25
// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_const_whole.c
// Pins: a store through a cast into an element of a structure that is `const` as a whole, a local, and a global through a pointer local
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

static const struct shelf cg = {{{1, 2}, {3, 4}}, 7};

int local(void)
{
  const struct shelf s = {{{1, 2}, {3, 4}}, 5};
  *(int *)&s.stock[1].id = 9;  // <- here
  return 0;
}

int global(void)
{
  const struct shelf *p = &cg;
  *(int *)&p->stock[1].id = 9;  // <- here
  return 0;
}
