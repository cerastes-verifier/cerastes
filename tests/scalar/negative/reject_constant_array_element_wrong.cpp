// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L35
// expect: rejected cerastes-unsupported_expression @ L47
// expect: rejected cerastes-unsupported_expression @ L59
// expect: rejected cerastes-unsupported_expression @ L71
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0020, question 1614: a constant that the front end computed without keeping what was written is refused as an element of an array of a body, written or kept
#include <string_view>
#include <cerastes.h>

// the front end computes 2; g++ 16, clang 21 and libc++ compute 1
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
// the same call alone: the front end keeps the expression behind the value
#define KEPT ((int)std::string_view("c").compare("a"))

// the compilers return 1
namespace in_local_constexpr_array
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  constexpr int a[1] = {DIFF};  // <- here
  return a[0];
}
}

// the front end keeps the call here and the compilers return 1
namespace in_local_constexpr_array_kept
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  constexpr int a[1] = {KEPT};  // <- here
  return a[0];
}
}

// the compilers return 1
namespace in_static_const_array
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  static constexpr int a[1] = {DIFF};  // <- here
  return a[0];
}
}

// the front end keeps the call here and the compilers return 1
namespace in_static_const_array_kept
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  static constexpr int a[1] = {KEPT};  // <- here
  return a[0];
}
}

// the compilers return 1
namespace in_g_static_local_const
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  static const int a[1] = {DIFF};  // <- here
  return a[0];
}
}
