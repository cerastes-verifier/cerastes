// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L21
// mode: c++20
// twin: tests/memory/const_arr_ptr_null_written.c
// verify-options: --stdlib=libstdc++
// Pins: question 2018: the computed null of const_arr_ptr_null_library_local.cpp written with the number of libstdc++, `sizeof(std::string) - 32` (32 there, 24 under libc++). Tied to libstdc++ (record 0083 item 9): the computed null is 0 only there.
// Pre-registered as the counterpart of const_arr_ptr_null_library_local.cpp (record 0083 item 9, question 2128): the same rule, the same lines, measured by the il-analyst on the base driver (S/il-analyst/counterparts.md) before any run of this file.
#include <string>
#include <cerastes.h>
static int g;

struct s {
  int *p[2];
  int n;
};

static const struct s K = {{(int *)(sizeof(std::string) - 32), &g}, 1};  // <- here

bool frozen()
{
  int *const F[2] = {(int *)(sizeof(std::string) - 32), &g};  // <- here
  int *p = F[0];
  return p == nullptr;
}

bool member()
{
  int *p = K.p[0];
  return p == nullptr;
}

int main()
{
  return 0;
}
