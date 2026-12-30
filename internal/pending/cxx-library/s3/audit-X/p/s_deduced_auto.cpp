#include <utility>
#include <type_traits>
#include <memory>
#include <vector>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { auto p = (std::pair<short, std::conditional_t<noexcept(imaxabs(k)), int, char>>*)nullptr; return (int)sizeof(*p); }
