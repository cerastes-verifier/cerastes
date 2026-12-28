// expect: rejected subscript_out_of_range @ L36
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: the write behind the array of `in_bound_write` is refused by the front end itself: it computes `compare` as the
// compilers do (EDG bug 0036), so the bound of `a` is 3 and `a[3]` is out of range. That error of the front end stands alone:
// the other units of this file, the constant that the front end computed (record 0020, question 1614) as the bound of a declared
// array, of a typedef and of a type under `sizeof`, are not reported here
//
//
#include <string_view>
#include <cerastes.h>

// g++ 16, clang 21 and libc++ compute 1; the front end computed 2 before the fix of EDG bug 0036
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)

// the compilers make an array of one element: `a[1]` is behind it
namespace in_bound_elem
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  [[maybe_unused]] int a[DIFF] = {};  // <- here
  a[1] = 2;
  return a[1];
}
}

// the compilers make an array of 3 elements: `a[3] = 1` writes behind it, and the size they return is 3
namespace in_bound_write
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] int a[std::string_view("c").compare("a") + (int)std::string_view("abc").find('c')] = {};  // <- here
  a[3] = 1;
  return (int)(sizeof a / sizeof a[0]);
}
}

// the compilers return 1
namespace in_bound_sizeof
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  [[maybe_unused]] int a[DIFF] = {};  // <- here
  return (int)(sizeof a / sizeof a[0]);
}
}

// the compilers return 1
namespace in_bound_typedef
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  typedef char Row[DIFF];  // <- here
  return (int)sizeof(Row);
}
}

// the compilers return 1
namespace in_bound_of_type
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return (int)sizeof(char[DIFF]);  // <- here
}
}

// the compilers return 1
namespace in_sizeof_bound_elem_k
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  [[maybe_unused]] int a[sizeof(char[DIFF])] = {};  // <- here
  return (int)(sizeof a / sizeof a[0]);
}
}
