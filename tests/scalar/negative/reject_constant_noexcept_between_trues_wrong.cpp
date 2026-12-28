// expect: rejected cerastes-side_effect_not_evaluated @ L16
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0084 C6, row 50 (R/b15) of the 62 wrong programs
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <string_view>
#include <cerastes.h>

#define T1 true
#define N2 noexcept(std::string_view("").find('a'))

// row 50 (R/b15): a dropped `noexcept` between two macro `true`s: the front end computes true, g++ 16 and clang 21 false
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  constexpr bool x = T1 != N2 && T1; return x;  // <- here
}

int main() { return f(1) == 1 ? 0 : 1; }
