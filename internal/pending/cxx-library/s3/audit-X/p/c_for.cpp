#include <utility>
#include <type_traits>
#include <memory>
#include <vector>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { int q = 1; for (constexpr bool size_type = noexcept(imaxabs(k)); n == 1;) { q = (int)sizeof(std::remove_const_t<std::conditional_t<size_type, int, char>>); break; } return q; }
