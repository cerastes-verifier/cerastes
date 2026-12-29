#include <cerastes.h>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
namespace n { int f(int k) CERASTES_ENSURES(r, r == k) { return k; } }
int main() CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::conditional_t<(sizeof(std::string) == 24), int, std::integral_constant<bool, n::f < n::f>>{});
}
