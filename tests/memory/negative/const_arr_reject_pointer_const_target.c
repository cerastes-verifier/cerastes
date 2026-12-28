// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/const_arr_ptr.c
// Pins: a pointer element that holds the address of a `const` object stays refused (M8, record 0078 items 7 and 11, question 1541)
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 1;
static const int *const Q[2] = {&K};  // <- here

int main(void)
{
  return Q[1] == NULL ? 0 : 1;
}
