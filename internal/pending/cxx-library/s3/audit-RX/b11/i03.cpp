#include <utility>
#include <type_traits>
#include <limits>
#include <array>
#include <cerastes.h>
struct SC { const int c; };
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
namespace a1 { using namespace std; } using namespace a1; int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof( pair<short, conditional_t<(std::is_trivial<SC>()), char, int>>); }
