// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-side_effect_not_evaluated @ L19
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0084, row 46 (R/a20) of the 62 wrong programs: a dropped constant behind macros, no call mark
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <string_view>
#include <cerastes.h>

#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define MIX (0 * (int)sizeof(std::string_view("").find('a')))
#define SZ ((int)sizeof(char[DIFF]))
#define TWO 2

// row 46 (R/a20): the value is a divisor: `x` is 0, so the program divides by zero
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  constexpr int x = TWO * (SZ - 1) + MIX * TWO; return 10 / x == 5 ? 2 : 0;  // <- here
}
