#include <utility>
#include <type_traits>
#include <iosfwd>
#include <cerastes.h>
struct SC { const int c; };
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6; typedef std::remove_const_t<char> e7;
_Pragma("GCC diagnostic push") struct std::ios_base { char a[sizeof(pair<short, common_type_t<is_trivial<SC>, true_type, char>>)]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::ios_base); }
