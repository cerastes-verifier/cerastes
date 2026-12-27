// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L39
// expect: rejected cerastes-unsupported_expression @ L56
// expect: rejected cerastes-unsupported_expression @ L74
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0020, question 1614: a constant that the front end computed without keeping what was written is refused as a `case` label, written in any way
#include <string_view>
#include <cerastes.h>

// the front end computes 2; g++ 16, clang 21 and libc++ compute 1
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)

// the compilers return 0: their label is 1
namespace in_case
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  switch (n + 1)
  {
    case DIFF:  // <- here
      return 2;
    default:
      return 0;
  }
}
}

// the compilers return 0: their label is 1
namespace in_case_cast
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  switch (n + 1)
  {
    case static_cast<int>(DIFF):  // <- here
      return 2;
    default:
      return 0;
  }
}
}

// the compilers return 0: their label is 1
namespace in_case_plus
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  switch (n + 1)
  {
    case DIFF + 0:  // <- here
      return 2;
    default:
      return 0;
  }
}
}

// the compilers return 0: their label is 1
namespace in_enum_switch
{
enum E { first = 1, second = 2 };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  switch (static_cast<E>(n + 1))
  {
    case static_cast<E>(DIFF):  // <- here
      return 2;
    default:
      return 0;
  }
}
}
