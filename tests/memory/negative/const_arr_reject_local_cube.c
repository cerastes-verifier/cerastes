// expect: rejected cerastes-unsupported_type @ L23
// expect: rejected cerastes-unsupported_type @ L29
// expect: rejected cerastes-unsupported_type @ L35
// expect: rejected cerastes-unsupported_type @ L41
// expect: rejected cerastes-unsupported_type @ L47
// expect: rejected cerastes-unsupported_type @ L53
// expect: rejected cerastes-unsupported_type @ L59
// mode: c23, c++20
// twin: tests/memory/const_arr_local_rows.c
// Pins: a `const` local array of three dimensions stays refused, with `const` written directly, on a typedef of the element or of the row or of the whole array, and with `__typeof__` (the array without `const` is accepted)
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

typedef int elem_t;
typedef const int celem_t;
typedef int row_t[2];
typedef const int crow_t[2];
typedef int cube_t[2][2][2];

int direct(void)
{
  const int c[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};  // <- here
  return c[1][1][1];
}

int on_element(void)
{
  const elem_t c[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};  // <- here
  return c[1][1][1];
}

int in_element(void)
{
  celem_t c[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};  // <- here
  return c[1][1][1];
}

int on_row(void)
{
  const row_t c[2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};  // <- here
  return c[1][1][1];
}

int in_row(void)
{
  crow_t c[2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};  // <- here
  return c[1][1][1];
}

int on_whole(void)
{
  const cube_t c = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};  // <- here
  return c[1][1][1];
}

int typeof_(void)
{
  const __typeof__(int) c[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};  // <- here
  return c[1][1][1];
}

int main(void)
{
  return 0;
}
