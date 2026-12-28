// expect: rejected cerastes-unsupported_type @ L15
// expect: rejected cerastes-unsupported_type @ L16
// mode: c23
// c-only: a `const` object without an initializer is an error in C++
// twin: tests/memory/const_arr_zero.c
// Pins: an array of structures and a matrix without an initializer with external linkage are refused (common symbols), as the one-dimensional array of integers is
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
};

const struct P A[2];  // <- here
const int R[2][2];  // <- here

int main(void)
{
  return 0;
}
