// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-unsupported_expression @ L43
// expect: rejected cerastes-unsupported_expression @ L55
// expect: rejected cerastes-unsupported_expression @ L67
// expect: rejected cerastes-unsupported_expression @ L79
// expect: rejected cerastes-unsupported_expression @ L94
// expect: rejected cerastes-unsupported_expression @ L117
// expect: rejected cerastes-unsupported_expression @ L129
// expect: rejected cerastes-unsupported_expression @ L141
// expect: rejected cerastes-unsupported_expression @ L154
// expect: rejected cerastes-unsupported_expression @ L168
// expect: rejected cerastes-unsupported_expression @ L181
// expect: rejected cerastes-unsupported_expression @ L195
// expect: rejected cerastes-unsupported_expression @ L210
// expect: rejected cerastes-unsupported_expression @ L222
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0020, question 1614: a constant that the front end computed without keeping what was written is refused where a statement of a body reads it: an initializer, a named constant, a `return`, a condition, a `switch`, a `case` label, an argument, a subscript, an assignment, a member and an element
#include <string_view>
#include <cerastes.h>

// the front end computes 2; g++ 16, clang 21 and libc++ compute 1
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)

// the compilers return 1
namespace in_init_sizeof
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int x{sizeof(char[DIFF])};  // <- here
  return x;
}
}

// the compilers return 1
namespace in_named_sizeof
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  constexpr int N = sizeof(char[DIFF]);  // <- here
  return N;
}
}

// the compilers return 1
namespace in_named_const_sizeof
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  const int N = sizeof(char[DIFF]);  // <- here
  return N;
}
}

// the compilers return 1
namespace in_return_sizeof
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return sizeof(char[DIFF]);  // <- here
}
}

// the compilers return 0
namespace in_cond_sizeof
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int x = 0;
  if (sizeof(char[DIFF]) == 2)  // <- here
  {
    x = 2;
  }
  return x;
}
}

// the compilers return 0
namespace in_switch_sizeof
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  switch (sizeof(char[DIFF]))  // <- here
  {
    case 2:
      return 2;
    default:
      return 0;
  }
}
}

// the compilers return 1
namespace in_argument_sizeof
{
int g(int x)
    CERASTES_REQUIRES(0 <= x && x < 10)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return g(sizeof(char[DIFF]));  // <- here
}
}

// the compilers return 1
namespace in_subscript_sizeof
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {0, 1, 2};
  return a[sizeof(char[DIFF])];  // <- here
}
}

// the compilers return 1
namespace in_assign_sizeof
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int x = 0;
  x += sizeof(char[DIFF]);  // <- here
  return x;
}
}

// the compilers return 1
namespace in_struct_local_plain
{
struct S { int x; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  S s {sizeof(char[DIFF])};  // <- here
  return s.x;
}
}

// the compilers return 1
namespace in_struct_assign
{
struct S { int x; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  S s {0};
  s.x = sizeof(char[DIFF]);  // <- here
  return s.x;
}
}

// the compilers return 1
namespace in_member_array_local_fs
{
struct S { int a[2]; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  constexpr S s {{sizeof(char[DIFF]), 0}};  // <- here
  return s.a[0];
}
}

// the compilers return 0: their label is 1
namespace in_case_sizeof
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  switch (n + 1)
  {
    case sizeof(char[DIFF]):  // <- here
      return 2;
    default:
      return 0;
  }
}
}

// the compilers return 1
namespace in_local_array2d_plain
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int a[2][2] = {{0, 0}, {0, sizeof(char[DIFF])}};  // <- here
  return a[1][1];
}
}

// the compilers return 1
namespace in_local_char_array
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  constexpr char a[2] = {sizeof(char[DIFF]), 0};  // <- here
  return a[0];
}
}
