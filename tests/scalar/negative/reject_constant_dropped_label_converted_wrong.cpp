// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L51
// expect: rejected cerastes-unsupported_expression @ L66
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0020, question 1614: a computed 0 that the front end converted to the type of a `switch` is refused as a `case` label too: the conversion loses what marks it as computed
#include <string_view>
#include <cerastes.h>

// the front end computes 2 and so the label 0; g++ 16, clang 21 and libc++ compute 1 and so the label 1
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)

// the compilers return 1
int on_unsigned(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  unsigned k = static_cast<unsigned>(n - 1);
  switch (k)
  {
    case DIFF % 2:  // <- here
      return 0;
    default:
      return 1;
  }
}

// the compilers return 1
int on_long(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  long k = static_cast<long>(n - 1);
  switch (k)
  {
    case DIFF % 2:  // <- here
      return 0;
    default:
      return 1;
  }
}

// the compilers return 1
int on_unsigned_long(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  unsigned long k = static_cast<unsigned long>(n - 1);
  switch (k)
  {
    case DIFF % 2:  // <- here
      return 0;
    default:
      return 1;
  }
}

// the compilers return 1
int on_long_long(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  long long k = static_cast<long long>(n - 1);
  switch (k)
  {
    case DIFF % 2:  // <- here
      return 0;
    default:
      return 1;
  }
}
