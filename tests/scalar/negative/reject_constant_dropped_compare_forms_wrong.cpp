// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-side_effect_not_evaluated @ L31
// expect: rejected cerastes-unsupported_expression @ L42
// expect: rejected cerastes-side_effect_not_evaluated @ L42
// expect: rejected cerastes-unsupported_expression @ L53
// expect: rejected cerastes-side_effect_not_evaluated @ L53
// expect: rejected cerastes-unsupported_expression @ L64
// expect: rejected cerastes-side_effect_not_evaluated @ L64
// expect: rejected cerastes-unsupported_expression @ L76
// expect: rejected cerastes-side_effect_not_evaluated @ L76
// expect: rejected cerastes-unsupported_expression @ L88
// expect: rejected cerastes-side_effect_not_evaluated @ L88
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0084, rows 26 (N/c09), 30 (N/b03), 31 (N/d13), 32 (N/c22), 33 (N/c08) and 34 (N/m06) of the 62 wrong programs: the value of a constant whose
// expression the front end dropped, read as a local, an element, a member; the kept expression holds calls of the library
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <string_view>
#include <cerastes.h>

// the front end computes 1 since the fork's 0036 (2 at the pin); the compilers agree
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define MIX (0 * (int)sizeof(std::string_view("").find('a')))

// row 26 (N/c09): a `constexpr` local
namespace row_N_c09
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  constexpr int x = (int)sizeof(char[DIFF]) + MIX; return x;  // <- here
}
}

// row 30 (N/b03): a local array's element
namespace row_N_b03
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  constexpr int a[1] = {(int)sizeof(char[DIFF]) + MIX}; return a[0];  // <- here
}
}

// row 31 (N/d13): a `static constexpr` local array
namespace row_N_d13
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  static constexpr int a[2] = {(int)sizeof(char[DIFF]) + MIX, 0}; return a[0];  // <- here
}
}

// row 32 (N/c22): an `unsigned long` element
namespace row_N_c22
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  constexpr unsigned long a[1] = {sizeof(char[DIFF]) + MIX}; return (int)a[0];  // <- here
}
}

// row 33 (N/c08): a member array
namespace row_N_c08
{
struct S { int a[1]; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  constexpr S s {{(int)sizeof(char[DIFF]) + MIX}}; return s.a[0];  // <- here
}
}

// row 34 (N/m06): a structure, then copied
namespace row_N_m06
{
struct S { int x; int y; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  constexpr S s {(int)sizeof(char[DIFF]) + 0 * (int)sizeof(std::string_view("").find('a')), 5}; S t = s; return t.x;  // <- here
}
}

int main() { return (row_N_c09::f(1) != 1) + (row_N_b03::f(1) != 1) + (row_N_d13::f(1) != 1) + (row_N_c22::f(1) != 1) + (row_N_c08::f(1) != 1) + (row_N_m06::f(1) != 1); }
