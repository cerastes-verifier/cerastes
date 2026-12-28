// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-side_effect_not_evaluated @ L19
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0084, row 28 (N/g15) of the 62 wrong programs: a dropped constant as a divisor
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <string_view>
#include <cerastes.h>

// the front end computes 1 since the fork's 0036 (2 at the pin); the compilers agree
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define MIX (0 * (int)sizeof(std::string_view("").find('a')))
#define SZ ((int)sizeof(char[DIFF]) + MIX)

// row 28 (N/g15): the constant is a divisor: `x - 1` is 0, so the program divides by zero (g++ 16 stops with a signal; clang 21 returns garbage)
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 10)
{
  constexpr int x = SZ; return 10 / (x - 1);  // <- here
}
