// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L42
// expect: rejected cerastes-unsupported_expression @ L54
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0020, question 1614: a constant that the front end computed without keeping what was written is refused as an element of a file-scope array, whether the front end kept the expression behind it or not
#include <string_view>
#include <cerastes.h>

// the front end computes 2; g++ 16, clang 21 and libc++ compute 1
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
// the same call alone: the front end keeps the expression behind the value
#define KEPT ((int)std::string_view("c").compare("a"))

// the compilers return 1
namespace in_garr_constexpr
{
constexpr int a[1] = {KEPT};  // <- here
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return a[0];
}
}

// the compilers return 1
namespace in_garr_const
{
const int a[1] = {KEPT};  // <- here
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return a[0];
}
}

// the compilers return 1
namespace in_garr_dropped
{
constexpr int a[1] = {DIFF};  // <- here
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return a[0];
}
}

// the compilers return 1
namespace in_garr_const_dropped
{
const int a[1] = {DIFF};  // <- here
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return a[0];
}
}
