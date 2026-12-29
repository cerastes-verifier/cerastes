// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_member.c
// Pins: a store through a cast into `id` of a member array of a local structure, its last element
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

int main(void)
{
  struct shelf s = {{{1, 2}, {3, 4}}, 0};
  s.stock[0].count = 1;
  *(int *)&s.stock[1].id = 9;  // <- here
  return s.n;
}
