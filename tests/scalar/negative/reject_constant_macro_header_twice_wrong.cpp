// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-side_effect_not_evaluated @ L20
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0084, row 60 (R/x01) of the 62 wrong programs: a dropped constant behind macros, no call mark
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <string_view>
#include <cerastes.h>

#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define MIX (0 * (int)sizeof(std::string_view("").find('a')))
#define SZ ((int)sizeof(char[DIFF]))

// row 60 (R/x01): one header included twice gives both literals
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  constexpr int x =
#include "../headers/constant_one.inc"
  + (SZ - 2) + MIX *  // <- here
#include "../headers/constant_one.inc"
  ; return x;
}

int main() { return f(1) == 0 ? 0 : 1; }
