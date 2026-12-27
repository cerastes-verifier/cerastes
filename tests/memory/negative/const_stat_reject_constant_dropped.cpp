// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L42
// expect: rejected cerastes-unsupported_expression @ L55
// expect: rejected cerastes-unsupported_expression @ L67
// expect: rejected cerastes-unsupported_expression @ L80
// expect: rejected cerastes-unsupported_expression @ L93
// expect: rejected cerastes-unsupported_expression @ L106
// expect: rejected cerastes-unsupported_expression @ L120
// expect: rejected cerastes-unsupported_expression @ L129
// expect: rejected cerastes-unsupported_expression @ L142
// expect: rejected cerastes-unsupported_expression @ L155
// expect: rejected cerastes-unsupported_expression @ L168
// expect: rejected cerastes-unsupported_expression @ L182
// mode: c++20
// twin: tests/memory/const_stat_constant_front_end_made.cpp
// Pins: record 0020, question 1614, and record 0078 items 4 and 5: a constant that the front end computed without keeping what was written is refused in a `static const` scalar local and in a `const` structure of static storage, read by name, by address, in a `static_assert` or a `case` label
#include <string_view>
#include <cerastes.h>

// the front end computes 2; g++ 16, clang 21 and libc++ compute 1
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

// the compilers return 1
namespace in_global_struct
{
struct S { int x; };
const S g = {DIFF};  // <- here
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return g.x;
}
}

// the compilers return 1
namespace in_global_struct_cexpr
{
struct S { int x; };
constexpr S g = {DIFF};  // <- here
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return g.x;
}
}

// the compilers return -1
namespace in_global_struct_zero
{
struct S { int x; };
const S g = {DIFF - 2};  // <- here
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  return g.x;
}
}

// the compilers reject the static_assert
namespace in_static_assert
{
struct S { int x; };
constexpr S g = {DIFF};  // <- here
static_assert(g.x == 2);
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
}

// the compilers take the default: 0
namespace in_case_label
{
struct S { int x; };
constexpr S g = {DIFF};  // <- here
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  switch (n * 0 + 2)
  {
  case g.x:
    return 2;
  default:
    return 0;
  }
}
}
