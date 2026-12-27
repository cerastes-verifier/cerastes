// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-side_effect_not_evaluated @ L24
// expect: rejected cerastes-unsupported_expression @ L35
// expect: rejected cerastes-side_effect_not_evaluated @ L35
// twin: tests/scalar/constant_front_end_made.cpp
// Pins: record 0084, rows 27 (N/d14) and 29 (N/d15) of the 62 wrong programs: the same as a bound and as a `case` label
// (today also `internal_inconsistency`, exit 3, at these two lines: half B fixes it)
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <string_view>
#include <cerastes.h>

// the front end computes 1 since the fork's 0036 (2 at the pin); the compilers agree
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define MIX (0 * (int)sizeof(std::string_view("").find('a')))
#define SZ ((int)sizeof(char[DIFF]) + MIX)

// row 27 (N/d14): used as a bound: `b` has one element, so `b[1]` is behind it (g++ 16 -O0 aborts, else the answer is garbage)
namespace row_N_d14
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  constexpr int x = SZ; int b[x] = {}; b[1] = 7; return b[1];  // <- here
}
}

// row 29 (N/d15): a `case` label: the label is 1, `n + 1` is 2: the compilers return 0
namespace row_N_d15
{
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  constexpr int x = SZ; switch (n + 1) { case x: return 2; default: return 0; }  // <- here
}
}

int main() { return row_N_d15::f(1) == 0 ? 0 : 1; }
