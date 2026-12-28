// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-side_effect_not_evaluated @ L19
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0084, row 44 (R/a11) of the 62 wrong programs: a dropped constant behind macros, no call mark
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <string_view>
#include <cerastes.h>

#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define MIX (0 * (int)sizeof(std::string_view("").find('a')))
#define SZ ((int)sizeof(char[DIFF]))
#define ZI int()

// row 44 (R/a11): `int()` for the zero
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == -1)
{
  constexpr int x = ZI + (SZ - 2) + MIX * ZI; return x;  // <- here
}

int main() { return f(1) == -1 ? 0 : 1; }
