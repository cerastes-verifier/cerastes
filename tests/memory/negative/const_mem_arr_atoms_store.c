// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_atoms.c
// Pins: a callee under `cerastes_owns(s->stock)` writes an element's `id` through a cast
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

void restock(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(s->stock))
    CERASTES_ENSURES(cerastes_owns(s->stock))
{
  s->stock[0].count = 5;
  *(int *)&s->stock[1].id = 9;  // <- here
}
