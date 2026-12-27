// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L50
// mode: c++20
// twin: tests/memory/const_arr_ptr_pick_written.c
// Pins: the same picked address as a cell of a row, of an array member of a `const` structure as an element structure's pointer member and as the scalar leaf of a structure with a pointer array member is refused
// Pre-registered from record 0078 item 7 (Part A) and the ruling of question 2018's sibling road, before edg-backend-b's build
#include <string>
#include <cerastes.h>

static int g;
static int h;

struct s {
  int *p[2];
  int n;
};

struct e {
  int *p;
  int n;
};

struct m {
  int *p;
  int *q[2];
};

static int *const R[1][2] = {{(sizeof(std::string) == 24) ? &g : &h, nullptr}};  // <- here
static const struct s K = {{(sizeof(std::string) == 24) ? &g : &h, &g}, 1};  // <- here
static const struct e E[2] = {{(sizeof(std::string) == 24) ? &g : &h, 1}, {&g, 2}};  // <- here
static const struct m M = {(sizeof(std::string) == 24) ? &g : &h, {&g, &g}};  // <- here

bool row()
{
  int *p = R[0][0];
  return p == &g;
}

bool member()
{
  int *p = K.p[0];
  return p == &g;
}

bool element()
{
  int *p = E[0].p;
  return p == &g;
}

bool scalar_leaf()
{
  int *p = M.p;
  return p == &g;
}

int main()
{
  return 0;
}
