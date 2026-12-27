// expect: rejected cerastes-unsupported_declaration @ L10
// mode: c23
// c-only: a `const` object without an initializer is an error in C++
// twin: tests/memory/const_arr_zero.c
// Pins: an array without an initializer with external linkage is refused (a common symbol)
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

const int Z[3];  // <- here

int main(void)
{
  return Z[0];
}
