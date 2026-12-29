// expect: rejected cerastes-unsupported_declaration @ L13
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_static.c
// Pins: an element structure with a `const` member and a matrix member stays refused (M8)
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
struct cell {
  const int id;
  int m[2][2];
};

struct cell v[1] = {{1, {{1, 2}, {3, 4}}}};  // <- here

int main(void)
{
  return 0;
}
