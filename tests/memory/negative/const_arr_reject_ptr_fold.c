// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23
// c-only: the C front end folds the whole comparison to a constant; C++ reads the element
// twin: tests/memory/const_arr_ptr.c
// Pins: the comparison of a `const` array of pointers with an address is folded whole by C: refused (read the element into a local first)
#include <cerastes.h>
#include <stddef.h>

static int x = 3;
static int *const Q[2] = {&x};

int main(void)
{
  int v = Q[0] == &x;  // <- here
  return v - 1;
}
