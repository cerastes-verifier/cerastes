// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_ptr_member.c
// Pins: a store through a cast into a `T *const` member of an element
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

struct slot {
  int *const cell;
  int n;
};

int main(void)
{
  int u = 3;
  int v = 4;
  struct slot a[2] = {{&u, 0}, {&v, 0}};
  *(int **)&a[1].cell = &u;  // <- here
  return a[0].n;
}
