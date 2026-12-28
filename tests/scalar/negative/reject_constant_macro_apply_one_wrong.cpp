// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-side_effect_not_evaluated @ L21
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0084, row 58 (R/e15) of the 62 wrong programs: a dropped constant behind macros, no call mark
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <string_view>
#include <cerastes.h>

#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define MIX (0 * (int)sizeof(std::string_view("").find('a')))
#define SZ ((int)sizeof(char[DIFF]))
#define ONE 1
#define F(a) a + (SZ - 2) + MIX * a
#define APPLY(f) f(ONE)

// row 58 (R/e15): `APPLY(F)` with `ONE`
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  constexpr int x = APPLY(F); return x;  // <- here
}

int main() { return f(1) == 0 ? 0 : 1; }
