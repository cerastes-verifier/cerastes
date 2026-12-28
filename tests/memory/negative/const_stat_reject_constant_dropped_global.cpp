// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L45
// expect: rejected cerastes-unsupported_expression @ L58
// expect: rejected cerastes-unsupported_expression @ L72
// mode: c++20
// twin: tests/memory/const_stat_constant_front_end_made.cpp
// Pins: record 0020, question 1614, and record 0078 items 4 and 5: a constant that the front end computed without keeping what was written is refused in a `const` structure at namespace scope, read by name, in a `static_assert` or a `case` label (its own file: the front end of half B reports these only when no function of the file is refused)
#include <string_view>
#include <cerastes.h>

// g++ 16, clang 21 and libc++ compute 1; the front end computed 2 before the fix of EDG bug 0036
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)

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

// the compilers accept the static_assert (the constant is 1); the object itself is refused
namespace in_static_assert
{
struct S { int x; };
constexpr S g = {DIFF};  // <- here
static_assert(g.x == 1);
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
