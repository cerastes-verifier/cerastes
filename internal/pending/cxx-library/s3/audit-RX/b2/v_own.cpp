#include <utility>
#include <type_traits>
#include <limits>
#include <cerastes.h>
struct SC { const int c; };
extern "C" int abs(int);
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
namespace o { struct U { int x; }; } struct E { int x; constexpr operator bool() const { return std::is_trivial<SC>::value; } }; extern E U; int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::pair<short, std::conditional_t< U, char, int>>); }
