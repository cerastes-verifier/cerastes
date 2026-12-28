// expect: rejected cerastes-unsupported_declaration @ L24
// expect: rejected cerastes-unsupported_declaration @ L28
// expect: rejected cerastes-unsupported_declaration @ L32
// expect: rejected cerastes-unsupported_declaration @ L36
// expect: rejected cerastes-unsupported_declaration @ L40
// expect: rejected cerastes-unsupported_declaration @ L44
// mode: c++20
// twin: tests/memory/const_arr_member_rows.c
// Pins: a `constexpr` structure with the same members stays refused
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct m {
  int g[2][2];
};

typedef int elem_t;
typedef int row_t[2];
typedef struct m melem_t;
typedef struct m mrow_t[2];

struct cube {
  int c[2][2][2];  // <- here
};

struct cube_elem {
  elem_t c[2][2][2];  // <- here
};

struct cube_row {
  row_t c[2][2];  // <- here
};

struct sm {
  struct m v[2];  // <- here
};

struct sm_elem {
  melem_t v[2];  // <- here
};

struct sm_row {
  mrow_t v;  // <- here
};

int use_cube()
{
  constexpr struct cube x = {{{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}};
  return x.c[1][1][1];
}

int use_cube_elem()
{
  constexpr struct cube_elem x = {{{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}};
  return x.c[1][1][1];
}

int use_cube_row()
{
  constexpr struct cube_row x = {{{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}};
  return x.c[1][1][1];
}

int use_sm()
{
  constexpr struct sm x = {{{{{1, 2}, {3, 4}}}, {{{5, 6}, {7, 8}}}}};
  return x.v[1].g[1][1];
}

int use_sm_elem()
{
  constexpr struct sm_elem x = {{{{{1, 2}, {3, 4}}}, {{{5, 6}, {7, 8}}}}};
  return x.v[1].g[1][1];
}

int use_sm_row()
{
  constexpr struct sm_row x = {{{{{1, 2}, {3, 4}}}, {{{5, 6}, {7, 8}}}}};
  return x.v[1].g[1][1];
}

int main()
{
  return 0;
}
