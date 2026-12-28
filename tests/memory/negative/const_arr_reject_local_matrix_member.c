// expect: rejected cerastes-unsupported_type @ L29
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_type @ L35
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_type @ L41
// expect: rejected cerastes-unsupported_expression @ L42
// expect: rejected cerastes-unsupported_type @ L47
// expect: rejected cerastes-unsupported_expression @ L48
// expect: rejected cerastes-unsupported_type @ L53
// expect: rejected cerastes-unsupported_expression @ L54
// mode: c23, c++20
// twin: tests/memory/const_arr_local_struct.c
// Pins: a `const` local array of structures with a matrix member stays refused, with `const` written directly, on a typedef of the element or of the row (the array without `const` is accepted)
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct m {
  int g[2][2];
};

typedef struct m melem_t;
typedef const struct m cmelem_t;
typedef struct m mrow_t[2];
typedef const struct m cmrow_t[2];

int direct(void)
{
  const struct m v[2] = {{{{1, 2}, {3, 4}}}, {{{5, 6}, {7, 8}}}};  // <- here
  return v[1].g[1][1];
}

int on_element(void)
{
  const melem_t v[2] = {{{{1, 2}, {3, 4}}}, {{{5, 6}, {7, 8}}}};  // <- here
  return v[1].g[1][1];
}

int in_element(void)
{
  cmelem_t v[2] = {{{{1, 2}, {3, 4}}}, {{{5, 6}, {7, 8}}}};  // <- here
  return v[1].g[1][1];
}

int on_row(void)
{
  const mrow_t v = {{{{1, 2}, {3, 4}}}, {{{5, 6}, {7, 8}}}};  // <- here
  return v[1].g[1][1];
}

int in_row(void)
{
  cmrow_t v = {{{{1, 2}, {3, 4}}}, {{{5, 6}, {7, 8}}}};  // <- here
  return v[1].g[1][1];
}

int main(void)
{
  return 0;
}
