// expect: rejected cerastes-unsupported_type @ L17
// expect: rejected cerastes-side_effect_not_evaluated @ L17
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0084 C3 (template arguments), row 37 (N/u01) of the 62 wrong programs: a type that a dropped `compare` picks
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <string_view>
#include <type_traits>
#include <cerastes.h>

#define CMP ((int)std::string_view("c").compare("a"))

// row 37 (N/u01): the template argument of the type is a constant of which the IL keeps nothing: the front end picks `int` (4) since 0036, the pin picked `long` (8)
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 4)
{
  constexpr int x = (int)sizeof(std::conditional_t<CMP == 2, long, int>) + 0 * (int)sizeof(std::string_view("").find('a')); return x;  // <- here
}

int main() { return f(1) == 4 ? 0 : 1; }
