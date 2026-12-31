#include <utility>
#include <type_traits>
#include <cerastes.h>
struct SC { const int c; };
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
namespace o { struct U {}; } int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4); int g(std::is_trivial<SC> U) { return (int)sizeof(std::pair<short, std::conditional_t<U, char, int>>); } int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::pair<short, std::conditional_t< int, char, int>>); }
