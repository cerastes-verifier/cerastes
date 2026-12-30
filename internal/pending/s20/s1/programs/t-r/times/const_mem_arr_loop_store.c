// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_loop.c
// Pins: a loop body writes `id` through a cast: the place of a local array holds the half
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

int main(void)
{
  struct item a[3] = {{1, 0}, {2, 0}, {3, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *(int *)&a[i].id = i;  // <- here
    i++;
  }
  return a[0].count >= 0 ? 0 : 1;
}
