// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_decl_local.c
// Pins: a store through a cast into the `id` of that array
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

int f(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  *(int *)&a[1].id = 9;  // <- here
  return a[0].id;
}
