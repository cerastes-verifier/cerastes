#include <type_traits>
#include <cerastes.h>
struct S { const int c; };
typedef std::remove_const_t<char> first;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1)
{
    return (int)sizeof(std::remove_const_t<std::common_type_t<std::is_trivial<S>, std::true_type, char>>);
}
