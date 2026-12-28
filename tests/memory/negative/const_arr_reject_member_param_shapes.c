// expect: rejected cerastes-unsupported_declaration @ L30
// expect: rejected cerastes-unsupported_declaration @ L34
// expect: rejected cerastes-unsupported_declaration @ L38
// expect: rejected cerastes-unsupported_declaration @ L42
// expect: rejected cerastes-unsupported_declaration @ L46
// expect: rejected cerastes-unsupported_declaration @ L50
// expect: rejected cerastes-unsupported_declaration @ L53
// expect: rejected cerastes-unsupported_declaration @ L58
// expect: rejected cerastes-unsupported_declaration @ L63
// expect: rejected cerastes-unsupported_declaration @ L68
// expect: rejected cerastes-unsupported_declaration @ L73
// expect: rejected cerastes-unsupported_declaration @ L78
// mode: c23, c++20
// twin: tests/memory/const_arr_member_param.c
// Pins: the same members in a by-value `const` parameter stay refused (the parameter without `const` is refused too)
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

int use_cube(const struct cube x)  // <- here
{
  return x.c[1][1][1];
}

int use_cube_elem(const struct cube_elem x)  // <- here
{
  return x.c[1][1][1];
}

int use_cube_row(const struct cube_row x)  // <- here
{
  return x.c[1][1][1];
}

int use_sm(const struct sm x)  // <- here
{
  return x.v[1].g[1][1];
}

int use_sm_elem(const struct sm_elem x)  // <- here
{
  return x.v[1].g[1][1];
}

int use_sm_row(const struct sm_row x)  // <- here
{
  return x.v[1].g[1][1];
}

int main(void)
{
  return 0;
}
