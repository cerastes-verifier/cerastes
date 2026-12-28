// expect: rejected cerastes-unsupported_type @ L10
// expect: rejected cerastes-unsupported_type @ L14
// mode: c23, c++20
// twin: tests/memory/const_arr_rows.c
// Pins: a `const` array of three dimensions stays refused, of static storage and as a frozen local (the local without `const` is accepted)
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static const int C[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};  // <- here

int frozen(void)
{
  const int c[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};  // <- here
  return c[0][0][0];
}

int main(void)
{
  return C[0][0][0] - 1;
}
