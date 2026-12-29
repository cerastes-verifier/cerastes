// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_member.c
// Pins: a callee that holds `owns(*s)` writes an element's `id` through a cast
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

void f(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  *(int *)&s->stock[1].id = 9;  // <- here
}
