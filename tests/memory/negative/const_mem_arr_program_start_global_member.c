// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_member.c
// Pins: `main` writes an element's `id` of a global structure's member array through a cast: `program_start` gives the half, so the store's row is the only one that refuses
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

static struct shelf gs = {{{1, 2}, {3, 4}}, 0};

int main(void)
{
  *(int *)&gs.stock[1].id = 9;  // <- here
  return 0;
}
