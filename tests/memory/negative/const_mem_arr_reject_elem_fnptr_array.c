// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_static.c
// Pins: an element structure with a `const` member and an array of function pointers stays refused (M8)
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
typedef int op_fn(int x);

struct table {
  const int id;
  op_fn *h[2];
};

struct table v[1] = {{1, {0, 0}}};  // <- here

int main(void)
{
  return 0;
}
