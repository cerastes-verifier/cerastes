// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_member.c
// Pins: the function that declares a `static` local structure writes an element's `id` of its member array through a cast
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

int f(void)
{
  static struct shelf ss = {{{1, 2}, {3, 4}}, 0};
  *(int *)&ss.stock[1].id = 9;  // <- here
  return 0;
}
