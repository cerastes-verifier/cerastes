// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L41
// expect: rejected cerastes-unsupported_expression @ L46
// mode: c++20
// twin: tests/memory/const_arr_ptr_null_written.c
// verify-options: --stdlib=libstdc++
// Pins: question 2018: the computed null of const_arr_ptr_null_callback.cpp written with the number of libstdc++, `sizeof(std::string) - 32` (32 there, 24 under libc++). Tied to libstdc++ (record 0083 item 9): the computed null is 0 only there.
// Pre-registered as the counterpart of const_arr_ptr_null_callback.cpp (record 0083 item 9, question 2128): the same rule, the same lines, measured by the il-analyst on the base driver (S/il-analyst/counterparts.md) before any run of this file.
#include <string>
#include <cerastes.h>
static int same(int x)
{
  return x;
}

struct ops {
  int (*f)(int);
  int n;
};

static int (*const F[1][2])(int) = {{(int (*)(int))(1 - 1), same}};  // <- here
static int (*const G[1][2])(int) = {{(int (*)(int))(sizeof(std::string) - 32), same}};  // <- here
static const struct ops O[2] = {{(int (*)(int))(1 - 1), 1}, {same, 2}};  // <- here
static const struct ops P[2] = {{(int (*)(int))(sizeof(std::string) - 32), 1}, {same, 2}};  // <- here

bool f()
{
  return F[0][0] == nullptr;
}

bool g()
{
  return G[0][0] == nullptr;
}

bool o()
{
  return O[0].f == nullptr;
}

bool p()
{
  return P[0].f == nullptr;
}

int main()
{
  return 0;
}
