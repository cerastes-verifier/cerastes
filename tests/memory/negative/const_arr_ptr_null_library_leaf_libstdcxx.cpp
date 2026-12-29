// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L30
// mode: c++20
// twin: tests/memory/const_arr_ptr_null_written.c
// verify-options: --stdlib=libstdc++
// Pins: question 2018: the computed null of const_arr_ptr_null_library_leaf.cpp written with the number of libstdc++, `sizeof(std::string) - 32` (32 there, 24 under libc++). Tied to libstdc++ (record 0083 item 9): the computed null is 0 only there.
// Pre-registered as the counterpart of const_arr_ptr_null_library_leaf.cpp (record 0083 item 9, question 2128): the same rule, the same lines, measured by the il-analyst on the base driver (S/il-analyst/counterparts.md) before any run of this file.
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

static const struct m M = {(int *)(sizeof(std::string) - 32), {&g, &g}};  // <- here
static const struct s K[2] = {{(int *)(sizeof(std::string) - 32), 1}, {&g, 2}};  // <- here
static int *const T[1][2] = {{(int *)(sizeof(std::string) - 32), &g}};  // <- here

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
