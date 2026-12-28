// expect: error check @ L14
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_scalar.c
// Pins: record 0078 item 11 (b): the value read through a pointer global to a `const` scalar is its initializer's
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

static const int *gp = &K;

int main(void)
{
  CERASTES_CHECK(*gp == 6);
  return gp == NULL;
}
