// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L37
// expect: rejected cerastes-unsupported_expression @ L50
// expect: rejected cerastes-unsupported_expression @ L62
// expect: rejected cerastes-unsupported_expression @ L73
// expect: rejected cerastes-unsupported_expression @ L84
// expect: rejected cerastes-unsupported_expression @ L94
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: record 0084 and record 0020 question 1609, rows 21 (K/z21) and 22 (K/z14) of the 62 wrong programs, as variants that reach the encoder (the rows' own
// `a[3] = 1` is now the front end's error 175), and the other five bounds of `reject_constant_dropped_bound_wrong.cpp`: a bound that holds `compare` and `find`
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <string_view>
#include <cerastes.h>

// since the fork's 0036 `compare` is 1 in the front end (2 at the pin) and the compilers agree: the bounds are 1 and 3
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)

namespace in_bound_elem
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  [[maybe_unused]] int a[DIFF] = {};  // <- here
  a[0] = 2;
  return a[0];
}
}

// row 21 (K/z21): an array of 3 elements; the program of `reject_constant_dropped_bound_wrong.cpp`'s second function without the write behind the array
namespace in_bound_write
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 3)
{
  [[maybe_unused]] int a[std::string_view("c").compare("a") + (int)std::string_view("abc").find('c')] = {};  // <- here
  a[2] = 1;
  return a[2] + 2;
}
}

// row 22 (K/z14): `compare + 2`, a bound of 3
namespace in_bound_compare_plus
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 3)
{
  [[maybe_unused]] int a[std::string_view("c").compare("a") + 2 + (int)std::string_view("").find('a') * 0] = {};  // <- here
  a[2] = 1;
  return a[2] + 2;
}
}

namespace in_bound_sizeof
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] int a[DIFF] = {};  // <- here
  return a[2] + 2;
}
}

namespace in_bound_typedef
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  typedef char Row[DIFF];  // <- here
  return (int)sizeof(Row);
}
}

namespace in_bound_of_type
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  return (int)sizeof(char[DIFF]);  // <- here
}
}

namespace in_sizeof_bound_elem_k
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] int a[sizeof(char[DIFF])] = {};  // <- here
  return a[2] + 2;
}
}

int main() { return (in_bound_elem::f(1) != 2) + (in_bound_write::f(1) != 3) + (in_bound_compare_plus::f(1) != 3) + (in_bound_sizeof::f(1) != 1) + (in_bound_typedef::f(1) != 1) + (in_bound_of_type::f(1) != 1) + (in_sizeof_bound_elem_k::f(1) != 1); }
