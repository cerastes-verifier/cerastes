#include <type_traits>
#include <utility>
#include <cerastes.h>
struct S { const int c; };
typedef std::pair<short, char> first;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::pair<short, std::common_type_t<std::is_trivial<S>, std::true_type, char>>);
}
