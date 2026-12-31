#include <utility>
#include <type_traits>
#include <iosfwd>
#include <cerastes.h>
struct SC { const int c; };
typedef std::remove_const_t<char> e0; typedef std::remove_const_t<int> e1;
struct std::ios_base { char a[sizeof(remove_const_t<common_type_t<is_trivial<SC>, true_type, char>>)]; };
struct Own { std::ios_base b; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(Own); }
