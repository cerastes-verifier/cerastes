#include <array>
#include <type_traits>
#include <cerastes.h>
extern "C" int abs(int);
struct loc { int x; };
typedef std::array<char, 1> a1; typedef std::array<char, 2> a2; typedef std::integral_constant<int, 1> i1; typedef std::integral_constant<int, 2> i2;
namespace app { int g(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { constexpr int loc = 1; return std::integral_constant<int, loc>::value; } } int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return app::g(n); }
