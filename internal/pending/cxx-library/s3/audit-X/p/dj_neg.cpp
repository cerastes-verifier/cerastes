#include <utility>
#include <type_traits>
#include <cerastes.h>
struct SC { const int c; };
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 2) { return (int)sizeof(std::pair<char, std::conjunction<std::negation<std::is_trivial<SC>>, std::rank<int>>::value_type>); }
