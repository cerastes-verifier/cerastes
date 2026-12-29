// expect: rejected cerastes-unsupported_declaration @ L18
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_static.c
// Pins: an element structure that holds an array of structures with a `const` member stays refused (M8)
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

struct shelf v[1] = {{2, {{1, 2}, {3, 4}}}};  // <- here

int main(void)
{
  return 0;
}
