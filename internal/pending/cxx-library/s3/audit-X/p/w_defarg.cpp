#include <utility>
#include <type_traits>
#include <memory>
#include <functional>
#include <ranges>
#include <compare>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
struct SC { const int c; };
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
int g(int x = (int)sizeof(std::remove_const_t<std::conditional_t<noexcept(imaxabs(k)), int, char>>)) CERASTES_ENSURES(r, r == x) { return x; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return g(); }
