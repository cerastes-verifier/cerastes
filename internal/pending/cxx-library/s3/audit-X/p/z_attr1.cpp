#include <utility>
#include <type_traits>
#include <cerastes.h>
extern "C" int abs(int);
typedef std::pair<short, int> earlier;
typedef std::pair<short, char> earlier2;
namespace [[]] std { typedef pair<short, conditional_t<noexcept(abs(1)), int, char>> T; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::T); }
