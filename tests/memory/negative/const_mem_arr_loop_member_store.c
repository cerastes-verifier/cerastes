// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_loop_places.c
// Pins: a loop body writes `id` through a cast in the member array of a local structure
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

struct shelf {
  int n;
  struct item stock[2];
};

int main(void)
{
  struct shelf s = {2, {{1, 2}, {3, 4}}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    *(int *)&s.stock[i].id = 9;  // <- here
    i++;
  }
  return s.n == 2 ? 0 : 1;
}
