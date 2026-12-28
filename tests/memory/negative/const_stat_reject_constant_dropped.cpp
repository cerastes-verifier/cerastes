// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L37
// expect: rejected cerastes-unsupported_expression @ L50
// expect: rejected cerastes-unsupported_expression @ L62
// expect: rejected cerastes-unsupported_expression @ L75
// expect: rejected cerastes-unsupported_expression @ L88
// expect: rejected cerastes-unsupported_expression @ L101
// expect: rejected cerastes-unsupported_expression @ L115
// mode: c++20
// twin: tests/memory/const_stat_constant_front_end_made.cpp
// Pins: record 0020, question 1614, and record 0078 items 4 and 5: a constant that the front end computed without keeping what was written is refused in a `static const` scalar local and in a `const` structure of static storage in a function, read by name and by address
#include <string_view>
#include <cerastes.h>

// g++ 16, clang 21 and libc++ compute 1; the front end computed 2 before the fix of EDG bug 0036
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)

// the compilers return 1
namespace in_static_local_name
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  static const int k = (int)sizeof(char[DIFF]);  // <- here
  return k;
}
}

// the compilers return 1
namespace in_static_local_addr
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  static const int k = (int)sizeof(char[DIFF]);  // <- here
  const int* p = &k;
  return *p;
}
}

// the compilers return 1
namespace in_static_local_cexpr
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  static constexpr int k = (int)sizeof(char[DIFF]);  // <- here
  return k;
}
}

// the compilers return -1
namespace in_static_local_zero
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  static const int k = (int)sizeof(char[DIFF]) - 2;  // <- here
  return k;
}
}

// the compilers return 1
namespace in_static_struct
{
struct S { int x; int y; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  static const S g = {(int)sizeof(char[DIFF]), 1};  // <- here
  return g.x;
}
}

// the compilers return -1
namespace in_static_struct_tail_zero
{
struct S { int x; int y; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  static const S g = {1, (int)sizeof(char[DIFF]) - 2};  // <- here
  return g.y;
}
}

// the compilers return 1
namespace in_static_struct_addr
{
struct S { int x; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  static constexpr S g = {(int)sizeof(char[DIFF])};  // <- here
  const S* p = &g;
  return p->x;
}
}

// the compilers return 1
namespace in_static_array_member
{
struct S { int a[2]; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  static const S g = {{(int)sizeof(char[DIFF]), 0}};  // <- here
  return g.a[0];
}
}
