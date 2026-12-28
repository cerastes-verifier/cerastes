// expect: rejected cerastes-unsupported_type @ L23
// expect: rejected cerastes-unsupported_type @ L29
// expect: rejected cerastes-unsupported_type @ L35
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_type @ L41
// expect: rejected cerastes-unsupported_expression @ L42
// mode: c++20
// twin: tests/memory/const_arr_local_struct.c
// Pins: `constexpr` and `using` spellings of a `const` local array of three dimensions and of structures with a matrix member stay refused
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct m {
  int g[2][2];
};

using ce = const int;
using cma = const struct m[2];

int cube_constexpr(void)
{
  constexpr int c[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};  // <- here
  return c[1][1][1];
}

int cube_using(void)
{
  ce c[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};  // <- here
  return c[1][1][1];
}

int sm_constexpr(void)
{
  constexpr struct m v[2] = {{{{1, 2}, {3, 4}}}, {{{5, 6}, {7, 8}}}};  // <- here
  return v[1].g[1][1];
}

int sm_using(void)
{
  cma v = {{{{1, 2}, {3, 4}}}, {{{5, 6}, {7, 8}}}};  // <- here
  return v[1].g[1][1];
}

int main(void)
{
  return 0;
}
