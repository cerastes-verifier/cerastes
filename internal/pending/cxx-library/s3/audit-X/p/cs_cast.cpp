#include <limits>
#include <span>
#include <utility>
#include <type_traits>
#include <cerastes.h>
struct SC { const int c; };
typedef std::remove_const_t<int> e1; typedef std::remove_const_t<unsigned char> e2; typedef std::remove_const_t<char> e4;
typedef std::type_identity_t<int> e5; typedef std::type_identity_t<unsigned char> e6; typedef std::pair<short, int> e7; typedef std::pair<short, char> e8;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return (int)static_cast<std::remove_const_t<std::conditional_t<std::numeric_limits<unsigned char>::is_signed < std::is_trivial<SC>(), unsigned char, int>>>(n * 257 - 256); }
