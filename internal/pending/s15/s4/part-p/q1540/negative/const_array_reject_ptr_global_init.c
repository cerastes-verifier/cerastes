// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 (b) with record 0041 item 7: `f` reads a pointer global that holds a `const` array's address with no `reads(gp)` (S15's refusal of the initializer is lifted; question 1540)
// Measured on the built code of Part P before it was written
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};
static const int *gp = K;

int f(void)
{
  return gp == 0 ? K[0] : 1;  // <- here
}
