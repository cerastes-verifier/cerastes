// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L43
// expect: rejected cerastes-unsupported_expression @ L60
// expect: rejected cerastes-unsupported_expression @ L79
// expect: rejected cerastes-unsupported_expression @ L95
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0020, question 1614: a constant that the front end computed without keeping what was written is refused in a loop's bound, its invariant, its measure and a `CERASTES_CHECK`; L12 is the macro's own line, where the written member call is also reported
#include <string_view>
#include <cerastes.h>
// g++ 16, clang 21 and libc++ compute 1; the front end computed 2 before the fix of EDG bug 0036
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)

// the compilers return 1
namespace in_loop_bound
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && s == i)
  CERASTES_DECREASES(2 - i)
  for (i = 0; i < sizeof(char[DIFF]); ++i)  // <- here
  {
    ++s;
  }
  return s;
}
}

// the compilers return 1
namespace in_loop_bound_while
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int s = 0;
  CERASTES_INVARIANT(0 <= s && s <= 2)
  CERASTES_DECREASES(2 - s)
  while (s < static_cast<int>(sizeof(char[DIFF])))  // <- here
  {
    ++s;
  }
  return s;
}
}

// the claim `i <= 1` of the invariant is false with their 1
namespace in_invariant
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= sizeof(char[DIFF]) && s == i)  // <- here
  CERASTES_DECREASES(2 - i)
  for (i = 0; i < 2; ++i)
  {
    ++s;
  }
  return s;
}
}

// their measure is -1 - i, negative at the loop's entry
namespace in_measure
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(static_cast<int>(sizeof(char[DIFF])) - 2 - i)  // <- here
  while (i < 1)
  {
    ++i;
  }
  return 2;
}
}

// their `check` is false
namespace in_check
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  CERASTES_CHECK(sizeof(char[DIFF]) == 2);  // <- here
  return 2;
}
}
