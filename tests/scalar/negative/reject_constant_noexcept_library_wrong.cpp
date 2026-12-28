// expect: rejected cerastes-side_effect_not_evaluated @ L16
// expect: rejected cerastes-side_effect_not_evaluated @ L27
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0084 C6, rows 35 (N/f05) and 36 (N/k02) of the 62 wrong programs: `noexcept` of a library function is the library's answer
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <string_view>
#include <cerastes.h>

// row 35 (N/f05): `noexcept` of `find` is the library's answer: false in the front end's libc++, true in libstdc++, so g++ 16 and clang 21 return 1
namespace row_N_f05
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  constexpr int x = (int)noexcept(std::string_view("").find('a')) + 0 * (int)sizeof(int); return x;  // <- here
}
}

// row 36 (N/k02): the same as a divisor: with `noexcept` true the program divides by zero
namespace row_N_k02
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 10)
{
  constexpr int x = (int)noexcept(std::string_view("").find('a')) + 0 * (int)sizeof(int); return 10 / (1 - x);  // <- here
}
}
