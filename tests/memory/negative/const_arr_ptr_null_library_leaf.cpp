// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L30
// mode: c++20
// twin: tests/memory/const_arr_ptr_null_written.c
// Pins: the same computed null as a pointer leaf of an element structure, as a cell of a row of pointers and as the scalar leaf of a structure with a pointer array member
// Pre-registered from record 0078 item 7 (Part A) and the ruling on question 2018, before edg-backend-b's build
#include <string>
#include <cerastes.h>

static int g;

struct s {
  int *p;
  int n;
};

struct m {
  int *p;
  int *q[2];
};

static const struct m M = {(int *)(sizeof(std::string) - 24), {&g, &g}};  // <- here
static const struct s K[2] = {{(int *)(sizeof(std::string) - 24), 1}, {&g, 2}};  // <- here
static int *const T[1][2] = {{(int *)(sizeof(std::string) - 24), &g}};  // <- here

bool leaf()
{
  int *p = K[0].p;
  return p == nullptr;
}

bool row()
{
  int *p = T[0][0];
  return p == nullptr;
}

bool scalar_leaf()
{
  int *p = M.p;
  return p == nullptr;
}

int main()
{
  return 0;
}
