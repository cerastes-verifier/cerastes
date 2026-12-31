#include <utility>
#include <type_traits>
#include <memory>
#include <vector>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { static constexpr bool ar[1] = {noexcept(imaxabs(k))}; auto& [size_type] = ar; return (int)sizeof(std::remove_const_t<std::conditional_t<size_type, int, char>>); }
