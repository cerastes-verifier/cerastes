// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 11 (b) over item 4's scalar block: `&K` as a pointer global's initial value, read in `main` (the pin `const_stat_scalar_reject_ptr_global_init.c` of Part G1, lifted; question 1540)
// Measured on the built code of Part P before it was written
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

static const int *gp = &K;

int main(void)
{
  CERASTES_CHECK(*gp == 5);
  return gp == NULL;
}
