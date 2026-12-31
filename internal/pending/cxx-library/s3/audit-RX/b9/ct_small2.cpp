#include <utility>
#include <type_traits>
#include <limits>
#include <memory>
#include <array>
#include <cerastes.h>
struct SC { const int c; };
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(std::common_type_t<std::is_standard_layout<std::unique_ptr<int>>::type, std::true_type, char>); }
