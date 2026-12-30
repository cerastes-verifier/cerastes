#include <utility>
#include <type_traits>
#include <iosfwd>
#include <cerastes.h>
struct SC { const int c; };
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6; typedef std::remove_const_t<char> e7;
struct std::ios_base { int z; static const int k; }; const int std::ios_base::k = sizeof(pair<short, common_type_t<is_trivial<SC>, true_type, char>>);
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return std::ios_base::k; }
